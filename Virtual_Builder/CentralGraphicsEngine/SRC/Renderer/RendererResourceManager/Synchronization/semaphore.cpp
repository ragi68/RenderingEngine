#include "semaphore.h"

namespace VBuild{
	semaphore::semaphore(VkDevice device) : _device(device) {

		VkSemaphoreCreateInfo sInfo{};
		sInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
		if (vkCreateSemaphore(_device, &sInfo, nullptr, &_semaphore) != VK_SUCCESS)
			throw std::runtime_error("semaphore failed!");

	}
	semaphore::~semaphore()
	{
		vkDestroySemaphore(_device, _semaphore, nullptr);
	}
}
