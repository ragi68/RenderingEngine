#include "fence.h"

VBuild::fence::fence(VkDevice device) : _device(device){



	VkFenceCreateInfo fenceInfo{};
	fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
	fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

	if (vkCreateFence(_device, &fenceInfo, nullptr, &_fence) != VK_SUCCESS)
		throw std::runtime_error("fence unable to be created");

	
}

VBuild::fence::~fence()
{

	vkDestroyFence(_device, _fence, nullptr);

}
