#include "CommandPool.h"

namespace VBuild {
	commandpool::commandpool(VkDevice device, uint32_t family) : _device(device) {
		VkCommandPoolCreateInfo poolInfo{};
		poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
		poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
		poolInfo.queueFamilyIndex = family;

		if (vkCreateCommandPool(_device, &poolInfo, nullptr, &_commandpool) != VK_SUCCESS)
			std::runtime_error("failed to create command pool");
	}

	commandpool::~commandpool() {
		vkDestroyCommandPool(_device, _commandpool, nullptr);
	}
}