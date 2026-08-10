#include "RenderResourceManager.h"

namespace VBuild {
	RenderResourceManager::RenderResourceManager(Device& device, SurfaceKHR& surface, Window& window, 
		PipelineDescription desc) :
		_device(device), _surface(surface), _window(window),
		_swapchain(_device, _surface, window.getWindowPointer()),
		_renderPass(_device, _swapchain),
		_pipeline(_device, _renderPass, desc),
		_framebuffer(_device, _renderPass, _swapchain)
	{

	}

	void RenderResourceManager::createFrameResources() {
		_frames_in_flight.clear();
		_frames_in_flight.reserve(FRAMES_IN_FLIGHT);

		for (uint32_t i = 0; i < FRAMES_IN_FLIGHT; i++) {
			_frames_in_flight.emplace_back(_device);
		}


		current_frame = 0;
	}

	void RenderResourceManager::recreateSwapchainResources()
	{
		vkDeviceWaitIdle(_device.device());

		VkSurfaceFormatKHR format = _swapchain.getFormat();

		_swapchain.destroyImageViews();
		_framebuffer.destroyFramebuffers();
		_swapchain.createSwapchain(_device, _surface, _window.getWindowPointer());
		_swapchain.createImageViews();

		if (_swapchain.getFormat().format != format.format) {
			//recreate renderpass
		}

		_framebuffer.createFrameBuffers(_device, _renderPass, _swapchain);
		
	}
}