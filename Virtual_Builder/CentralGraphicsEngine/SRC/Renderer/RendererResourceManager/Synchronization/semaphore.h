#pragma once
#include <vulkan/vulkan.h>
#include <iostream>
#include <vector>

namespace VBuild {
	class semaphore {
	public:
		semaphore() = default;
		semaphore(VkDevice device);
		~semaphore();

		inline const VkSemaphore getSemaphore() const { return _semaphore; }
	private:
		VkSemaphore _semaphore;
		VkDevice _device;
	};
}