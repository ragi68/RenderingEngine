#pragma once
#include <vulkan/vulkan.h>
#include <iostream>
#include <vector>
namespace VBuild {
	class fence {
	public:
		fence() = default;
		fence(VkDevice device);
		~fence();
		inline const VkFence getFence() const { return _fence; }
		inline void reset() const { vkResetFences(_device, 1, &_fence); }
		inline void wait() const { vkWaitForFences(_device, 1, &_fence, VK_TRUE, UINT64_MAX); }

	private:
		VkDevice _device;
		VkFence _fence;
	};
}