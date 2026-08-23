#pragma once
#include <vulkan/vulkan.h>
#include "Swapchain/swapchain.h"

namespace VBuild {
	class Renderpass {
	public:
		Renderpass() = delete;
		Renderpass(Device& device, Swapchain& swapchain);
		inline VkRenderPass getRenderPass() const { return _renderpass; }
		~Renderpass();

		Renderpass(const Renderpass&) = delete;
		Renderpass& operator=(const Renderpass&) = delete;
		Renderpass(Renderpass&&) = delete;
		Renderpass& operator=(Renderpass&&) = delete;


	private:
		Device& _device;
		VkRenderPass _renderpass = VK_NULL_HANDLE;


	};
}