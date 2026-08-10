#pragma once

#include "vulkan/vulkan.h"
#include "Renderer/Main/Device/Device.h"
#define DescriptorSetLayout VkDescriptorSetLayout
namespace VBuild {
	class DescriptorSet {
	public:
		DescriptorSet(Device& device, VkDescriptorPool pool, DescriptorSetLayout& layout) : device(device){


			VkDescriptorSetAllocateInfo allocInfo{};
			allocInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
			allocInfo.descriptorPool = pool;
			allocInfo.descriptorSetCount = 1;
			allocInfo.pSetLayouts = &layout;
			vkAllocateDescriptorSets(device.device(), &allocInfo, &_set);
		}

		inline VkDescriptorSet getSet() const { return _set; }

		void writeBuffer(VkBuffer buf, VkDeviceSize size) {
			VkDescriptorBufferInfo bufferInfo{};
			bufferInfo.buffer = buf;
			bufferInfo.offset = 0;
			bufferInfo.range = size;

			VkWriteDescriptorSet write{};
			write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
			write.descriptorCount = 1;
			write.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
			write.dstSet = _set;
			write.dstBinding = 0;
			write.pBufferInfo = &bufferInfo;

			vkUpdateDescriptorSets(device.device(), 1, &write, 0, nullptr);
		}

	private:
		VkDescriptorSet _set = VK_NULL_HANDLE;

		Device& device;
	};
}