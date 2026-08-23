#include "framebuffer.h"


namespace VBuild {
	framebuffer::framebuffer(Device& device, Renderpass& renderpass, Swapchain& swapchain) : 
		_device(device),
		_depBuf(device, swapchain.getExtent()),
		_idBuf(device, swapchain.getExtent())
	{
		createFrameBuffers(device, renderpass, swapchain);
	}
	void framebuffer::createFrameBuffers(Device& device, Renderpass& renderpass, Swapchain& swapchain)
	{
		_depBuf.recreateDepthBuffer(swapchain.getExtent());
		_idBuf.recreateIDBuffer(swapchain.getExtent());
		_frameBuffers.resize(swapchain.getImageViews().size());
		for (size_t i = 0; i < swapchain.getImageViews().size(); i++) {
			//change to array in abstraction for extendability
			const VkImageView attachments[] = {swapchain.getImageViews()[i], _depBuf.getView(), _idBuf.getView()};

			VkFramebufferCreateInfo framebufferInfo{};
			framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
			framebufferInfo.attachmentCount = 3;
			framebufferInfo.pAttachments = attachments;
			framebufferInfo.renderPass = renderpass.getRenderPass();
			framebufferInfo.layers = 1;
			framebufferInfo.height = swapchain.getExtent().height;
			framebufferInfo.width = swapchain.getExtent().width;

			VkResult res = vkCreateFramebuffer(_device.device(), &framebufferInfo, nullptr, &_frameBuffers[i]);
			if (res != VK_SUCCESS) {
				std::cerr << "vkCreateFramebuffer failed: " << res << "\n";
				std::cerr << "attachmentCount: " << framebufferInfo.attachmentCount
					<< ", width: " << framebufferInfo.width
					<< ", height: " << framebufferInfo.height
					<< ", layers: " << framebufferInfo.layers << "\n";
				throw std::runtime_error("failed to create framebuffer!");
			}

		}
	}
	void framebuffer::destroyFramebuffers()
	{
		for (auto framebuffer : _frameBuffers) {
			vkDestroyFramebuffer(_device.device(), framebuffer, nullptr);
		}
	}
	framebuffer::~framebuffer()
	{
		destroyFramebuffers();
	}
}