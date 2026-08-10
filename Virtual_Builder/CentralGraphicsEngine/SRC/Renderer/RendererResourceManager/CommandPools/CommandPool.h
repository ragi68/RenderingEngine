#pragma once
#include <vulkan/vulkan.h>
#include <iostream>

namespace VBuild {
	class commandpool {
	public:
		commandpool() = default;
		commandpool(VkDevice device, uint32_t family);
		inline VkCommandPool getCommandPool() const { return _commandpool; }
		~commandpool();
	private:
		VkCommandPool _commandpool;
		VkDevice _device;
	};
}