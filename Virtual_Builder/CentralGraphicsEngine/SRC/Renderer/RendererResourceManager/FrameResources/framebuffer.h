#pragma once
#include "vulkan/vulkan.h"
#include <vector>
#include <iostream>
#include "Renderer/Main/Device/Device.h"
#include "Renderer/RendererResourceManager/RenderPipeline/renderpass.h"
#include "depthBuffer.h"
#include "IDBuffer.h"

namespace VBuild {
	class framebuffer {
	public:
		framebuffer() = default;
		framebuffer(Device& device, Renderpass& renderpass, Swapchain& swapchain);
		inline const std::vector<VkFramebuffer>& getFrameBuffer() const { return _frameBuffers; }
		inline const IDBuffer& getIDBuffer() const { return _idBuf; }
		void createFrameBuffers(Device& device, Renderpass& renderpass, Swapchain& swapchain);
		void destroyFramebuffers();

		~framebuffer();
	private:
		Device& _device;
		std::vector<VkFramebuffer> _frameBuffers;
		DepthBuffer _depBuf;
		IDBuffer _idBuf;
	};
}