#define NOMINMAX
#include "Renderer.h"

#ifdef _DEBUG
	#define ERR(x) throw std::runtime_error(x)
	const bool enableValidationLayers = true;
#else 
	const bool enableValidationLayers = false;
	#define ERR(x) std::abort()
#endif

namespace VBuild {

	Renderer::Renderer(Window& window) : win(window) {
		init_Vulkan();
	}

	void Renderer::init_Vulkan() {

		VkApplicationInfo appInfo{};
		appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
		appInfo.pApplicationName = "Builder Engine";
		appInfo.pEngineName = "Builder";

		appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
		appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);

		appInfo.apiVersion = VK_API_VERSION_1_0;

		VkInstanceCreateInfo instInfo{};
		instInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
		instInfo.pApplicationInfo = &appInfo;

		if (enableValidationLayers) {
			uint32_t layerCount;
			vkEnumerateInstanceLayerProperties(&layerCount, nullptr);

			std::vector<VkLayerProperties> layers(layerCount);
			vkEnumerateInstanceLayerProperties(&layerCount, layers.data());

			for (const auto& val_layer : _validation_layers) {
				bool layerFound = false;
				for (const auto& layer : layers) {
					if (strcmp(layer.layerName, val_layer) == 0) {
						layerFound = true;
						break;
					}
				}
				if (!layerFound) ERR("Validation Layer Not Found");
			}

			instInfo.enabledLayerCount = (uint32_t) _validation_layers.size();
			instInfo.ppEnabledLayerNames = _validation_layers.data();

		}
		else {
			instInfo.enabledLayerCount = 0;
		}

		uint32_t extensionCount;
		const char** extension_ptr;
		extension_ptr = glfwGetRequiredInstanceExtensions(&extensionCount);
		std::vector<const char*> _extensions(extension_ptr, extension_ptr + extensionCount);
		if (enableValidationLayers) {
			_extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
		}
		instInfo.enabledExtensionCount = static_cast<uint32_t>(_extensions.size());
		instInfo.ppEnabledExtensionNames = _extensions.data();
		if (vkCreateInstance(&instInfo, nullptr, &_instance) != VK_SUCCESS)
			ERR("Instance unable to be created.");

#ifdef _DEBUG
		_debug.emplace(_instance);
		VkResult d_Res = _debug->CreateDebugMessenger();
		if (d_Res != VK_SUCCESS) ERR("validation layer not initialized");
#endif
		_surfaceKHR = SurfaceKHR::createPlatformSurface(win.getWindowPointer());
		_surfaceKHR->createSurface(_instance);
		_devices.emplace(_instance, _surfaceKHR->getSurface());

		bufManager = std::make_unique<BufferResourceManager>(_devices.value());

		auto path = std::filesystem::path(__FILE__).parent_path() / "Compiled_Shaders";
		ShaderModule vertShader(_devices.value().device(), (path / "shader_vert.spv").string().c_str());
		ShaderModule fragShader(_devices.value().device(), (path / "shader_frag.spv").string().c_str());

		PipelineDescription desc{};

		desc.vertModule = &vertShader;
		desc.fragModule = &fragShader;
		desc.layoutSet = bufManager->getDescPoolAllocator().getUBOLayout();


		manager = std::make_unique<RenderResourceManager>(_devices.value(), *_surfaceKHR, win, desc);
		manager.get()->createFrameResources();

		bufManager->createMiscBuffer(sizeof(uint32_t), FRAMES_IN_FLIGHT);

		fragShader.destroyModule();
		vertShader.destroyModule();
	}

	void Renderer::draw(const drawList& list) {

		// Grab this frame-in-flight's command buffer and CPU/GPU sync fence.
		auto& cmd = manager.get()->getFramesInFlight()[current_frame].commandBuffer;
		const auto& fence = manager.get()->getFramesInFlight()[current_frame].fence;

		fence.wait();

		uint32_t pickedID;
		std::memcpy(&pickedID, bufManager->getMiscBuffer(current_frame).getMappedPtr(), sizeof(uint32_t));
		if (pickedID != 0xFFFFFFFF) {
			std::cout << pickedID;
		}

		/* 
		   Acquire the next available swapchain image to render into.
		   Signals imageSemaphore once the image is actually ready to be written.
		 */
		uint32_t imageIndex;
		VkResult res = manager.get()->getSwapchain().acquireNextImage(
			manager.get()->getFramesInFlight()[current_frame].imageSemaphore.getSemaphore(),
			imageIndex
		);

		// recreate swapchain if window surface changes and frame is invalid 
		if (res == VK_ERROR_OUT_OF_DATE_KHR) {
			manager.get()->recreateSwapchainResources();
			return;
		} else if (res != VK_SUCCESS && res != VK_SUBOPTIMAL_KHR) {
			throw std::runtime_error("fail!");
		}

		//reset fence to wait for this frames submission  
		fence.reset();
		
		//reset command buffer and record command buffer for current frame in flight
		cmd.reset();
		recordCommandBuffer(list, manager.get()->getFramesInFlight()[current_frame], imageIndex);


		//submission info
		VkSubmitInfo submitInfo{};
		submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

		// wait on image aquired semaphore before writing output so we don't overwrite current presented frame
		VkSemaphore waitSemaphores[] = { manager.get()->getFramesInFlight()[current_frame].imageSemaphore.getSemaphore() };
		VkPipelineStageFlags waitStages[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
		submitInfo.waitSemaphoreCount = 1;
		submitInfo.pWaitSemaphores = waitSemaphores;
		submitInfo.pWaitDstStageMask = waitStages;
		submitInfo.commandBufferCount = 1;
		const auto& buffer = manager.get()->getFramesInFlight()[current_frame].commandBuffer.getCommandBuffer();
		submitInfo.pCommandBuffers = &buffer;

		// signal render semaphore to so we know to render next frame
		VkSemaphore signalSemaphores[] = { manager.get()->getFramesInFlight()[current_frame].renderSemaphore.getSemaphore() };
		submitInfo.signalSemaphoreCount = 1;
		submitInfo.pSignalSemaphores = signalSemaphores;


		// submit to graphics queue
		if (vkQueueSubmit(_devices.value().graphicsQueue(), 1, &submitInfo, 
			manager.get()->getFramesInFlight()[current_frame].fence.getFence()) != VK_SUCCESS)
			ERR("Submission failed!");

		// present image
		VkPresentInfoKHR presentInfo{};
		presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

		// wait on render sempahore to signal frame is done before presenting next one
		presentInfo.waitSemaphoreCount = 1;
		presentInfo.pWaitSemaphores = signalSemaphores;
		VkSwapchainKHR swapChains[] = { manager.get()->getSwapchain().getSwapchain()};
		presentInfo.swapchainCount = 1;
		presentInfo.pSwapchains = swapChains;
		presentInfo.pImageIndices = &imageIndex;

		VkResult res2 = vkQueuePresentKHR(_devices.value().presentationQueue(), &presentInfo);

		if (res2 == VK_ERROR_OUT_OF_DATE_KHR) {
			manager.get()->recreateSwapchainResources();
			return;
		}
		else if (res2 != VK_SUCCESS && res2 != VK_SUBOPTIMAL_KHR) {
			throw std::runtime_error("fail!");
		}
	}
	void Renderer::recordCommandBuffer(const drawList& list, FrameResource& frame, uint32_t imageIndex) {
		auto& cmd = frame.commandBuffer;

		// start recording command buffer
		cmd.begin();

		//begin renderpass for specific framebuffer image
		cmd.renderpassBegin(manager.get()->getFramebuffer().getFrameBuffer()[imageIndex],
			manager.get()->getRenderpass().getRenderPass(), manager.get()->getSwapchain().getExtent());

		// bind pipepline to this object
		cmd.bindPipeline(manager.get()->getPipeline().getPipeline());

		//set viewport and scissor on recording
		cmd.setViewportandScissor(manager.get()->getSwapchain().getExtent());

		//set vertex, index, and UBO per object and draw indexed
		for (const auto& obj : list) {
			cmd.bindVertexBuffer(bufManager->getVertexBuffer(obj.handle.obj.vertexID).getHandle());
			cmd.bindIndexBuffer(bufManager->getIndexBuffer(obj.handle.obj.indexID).getHandle());
			cmd.bindDescriptorSet(manager->getPipeline().getLayout(), bufManager->getUniformBuffer(obj.uboID).getSet());

			cmd.pushConstants(VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
				manager->getPipeline().getLayout(),0 , &(obj.uboID));
			vkCmdDrawIndexed(frame.commandBuffer.getCommandBuffer(),
				(uint32_t)bufManager->getIndexBuffer(obj.handle.obj.indexID).getSize(), 1, 0, 0, 0);
		}

		
		//end render pass 
		vkCmdEndRenderPass(frame.commandBuffer.getCommandBuffer());

		int32_t x = std::clamp<int32_t>(static_cast<int32_t>(mousePos.first), 0, static_cast<int32_t>(manager.get()->getSwapchain().getExtent().width) - 1);
		int32_t y = std::clamp<int32_t>(static_cast<int32_t>(mousePos.second), 0, static_cast<int32_t>(manager.get()->getSwapchain().getExtent().height) - 1);
		VkBufferImageCopy region{};
		region.bufferOffset = 0;
		region.bufferRowLength = 0;   // tightly packed
		region.bufferImageHeight = 0;
		region.imageSubresource = { VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1 };
		region.imageOffset = { static_cast<int32_t>(mousePos.first), static_cast<int32_t>(mousePos.second), 0 };
		region.imageExtent = { 1, 1, 1 };

		vkCmdCopyImageToBuffer(
			cmd.getCommandBuffer(),
			manager->getFramebuffer().getIDBuffer().getImage(),
			VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
			bufManager->getMiscBuffer(current_frame).getHandle(),   
			1,
			&region
		);



		if (vkEndCommandBuffer(frame.commandBuffer.getCommandBuffer()) != VK_SUCCESS)
			ERR("failed to record command buffer!");

		
	}

	Renderer::~Renderer() {
		vkDestroyInstance(_instance, nullptr);
	}

}
