#pragma once

#include "vertex.h"
#include "Renderer/BufferResourceManager/UniformBuffer/UniformBuffers.h"
#include "Renderer/Main/Device/Device.h"
#include "Renderer/BufferResourceManager/UniformBuffer/DescriptorSet.h"
#include "Renderer/BufferResourceManager/MemoryAllocation/MemAlloc.h"
#include "Renderer/BufferResourceManager/MiscTypeBuffers/MiscellaneousBuffers.h"
#include <type_traits>
#include <concepts>
#include <optional>


#define DescriptorSetLayout VkDescriptorSetLayout


namespace VBuild {

	template<typename T>
	concept VertexBuffer = std::is_same_v<T, Vertex>;

	template<typename T>
	concept UniformBuffer = std::is_same_v<T, MVP>;

	template <typename T>
	concept IndexBuffer = std::is_same_v<T, uint32_t>;

	template <typename T>
	concept MiscBuffer = std::is_same_v<T, INT_32>;

	template<typename T>
	concept BufferType = VertexBuffer<T> || UniformBuffer<T> || IndexBuffer<T> || MiscBuffer<T>;

	template<BufferType T>
	class Buffer {
	public:
		using value_type = T;
		Buffer(Device& d) : device(d) {
		}

		Buffer(Device& d, VkDescriptorPool pool, DescriptorSetLayout& layout, MemAlloc<MemTypes::UBO>& uboAlloc) requires UniformBuffer<T> : device(d) {
			VkBufferCreateInfo bufInfo{};
			bufInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
			bufInfo.size = sizeof(T);
			bufInfo.usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;
			bufInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
			vkCreateBuffer(device.device(), &bufInfo, nullptr, &buf);

			VkMemoryRequirements memReqs;
			vkGetBufferMemoryRequirements(device.device(), buf, &memReqs);

			auto mem = uboAlloc.allocateMemory(memReqs);
			vkBindBufferMemory(device.device(), buf, mem.block , mem.offset);

			ptr = uboAlloc.getMappedPtr(mem.offset);

			_descriptorSet.emplace(device, pool, layout);
			_descriptorSet->writeBuffer(buf, sizeof(T));
		}

		void update(const T& data) requires UniformBuffer<T> {
			memcpy(ptr, &data, sizeof(T));
		}

		void createMiscBuffer(uint32_t size) requires MiscBuffer<T> {
			VkBufferCreateInfo bufInfo{};
			bufInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
			bufInfo.size = size;
			bufInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
			bufInfo.usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT;

			vkCreateBuffer(device.device(), &bufInfo, nullptr, &buf);

			VkMemoryRequirements memReqs;
			vkGetBufferMemoryRequirements(device.device(), buf, &memReqs);

			VkMemoryAllocateInfo allocInfo{};
			VkDeviceMemory alloc;
			allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
			allocInfo.allocationSize = memReqs.size;
			allocInfo.memoryTypeIndex = device.findMemoryType(memReqs.memoryTypeBits,
				VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
			vkAllocateMemory(device.device(), &allocInfo, nullptr, &alloc);

			vkBindBufferMemory(device.device(), buf, alloc, 0);

			vkMapMemory(device.device(), alloc, 0, size, 0, &ptr);

		}

		void upload(const std::vector<T>& data, MemAlloc<MemTypes::DEVICE>& dev_alloc) requires VertexBuffer<T> || IndexBuffer<T> {
			//create device buffer with data
			VkBufferCreateInfo stagingBufInfo{};
			VkBuffer stagingBuf;
			stagingBufInfo.size = sizeof(T) * data.size();
			stagingBufInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
			stagingBufInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
			stagingBufInfo.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
			vkCreateBuffer(device.device(), &stagingBufInfo, nullptr, &stagingBuf);

			VkMemoryRequirements memReqs;
			vkGetBufferMemoryRequirements(device.device(), stagingBuf, &memReqs);

			VkMemoryAllocateInfo allocInfo{};
			VkDeviceMemory alloc;
			allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
			allocInfo.allocationSize = memReqs.size;
			allocInfo.memoryTypeIndex = device.findMemoryType(memReqs.memoryTypeBits,
				VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
			vkAllocateMemory(device.device(), &allocInfo, nullptr, &alloc);

			vkBindBufferMemory(device.device(), stagingBuf, alloc, 0);

			void* map;
			vkMapMemory(device.device(), alloc, 0, sizeof(T) * data.size(), 0, &map);

			memcpy(map, data.data(), data.size() * sizeof(T));
			vkUnmapMemory(device.device(), alloc);

			//mini-optimzation - if updating the vertex buffer then if the geometry size is the same keep memory in place
			// and just upload from CPU; otherwise do device-local staging. 
			if (buf != VK_NULL_HANDLE && count == data.size()) {

			} else {
				if (buf != VK_NULL_HANDLE) {
					vkDestroyBuffer(device.device(), buf, nullptr);
				}
				// create new device-local buffer
				VkBufferCreateInfo devLocbuffer{};
				devLocbuffer.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
				devLocbuffer.size = data.size() * sizeof(T);
				devLocbuffer.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

				if constexpr (IndexBuffer<T>)
					devLocbuffer.usage = VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
				else 
					devLocbuffer.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT;
				
				vkCreateBuffer(device.device(), &devLocbuffer, nullptr, &buf);

				vkGetBufferMemoryRequirements(device.device(), buf, &memReqs);
				auto mem = dev_alloc.allocateMemory(memReqs);
				vkBindBufferMemory(device.device(), buf, mem.block, mem.offset);
			} 

			//stage 3 copy from CPU to GPU for storage

			VkCommandPoolCreateInfo temp_pool{};
			temp_pool.queueFamilyIndex = device.graphicsQueueFamily();
			temp_pool.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;		
			temp_pool.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;

			VkCommandPool temp;
			vkCreateCommandPool(device.device(), &temp_pool, nullptr, &temp);

			VkCommandBufferAllocateInfo temp_buf{};
			temp_buf.commandPool = temp;
			temp_buf.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
			temp_buf.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
			temp_buf.commandBufferCount = 1;
			
			VkCommandBuffer temp_buffer;
			vkAllocateCommandBuffers(device.device(), &temp_buf, &temp_buffer);

			VkCommandBufferBeginInfo cmd_buf_begin_info{};
			cmd_buf_begin_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
			cmd_buf_begin_info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
			vkBeginCommandBuffer(temp_buffer, &cmd_buf_begin_info);

			VkBufferCopy buf_copy;
			buf_copy.size = data.size() * sizeof(T);
			buf_copy.dstOffset = 0;
			buf_copy.srcOffset = 0;

			vkCmdCopyBuffer(temp_buffer, stagingBuf, buf, 1, &buf_copy);
			vkEndCommandBuffer(temp_buffer);

			VkSubmitInfo temp_sub_info{};
			temp_sub_info.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;		
			temp_sub_info.commandBufferCount = 1;
			temp_sub_info.pCommandBuffers = &temp_buffer;
			vkQueueSubmit(device.graphicsQueue(), 1, &temp_sub_info, VK_NULL_HANDLE);
			vkQueueWaitIdle(device.graphicsQueue());

			vkDestroyBuffer(device.device(), stagingBuf, nullptr);
			vkFreeMemory(device.device(), alloc, nullptr);
			vkDestroyCommandPool(device.device(), temp, nullptr);
			
			count = data.size();
		}
		VkBuffer getHandle() const { return buf; };

		size_t getSize() const { return count; };

		inline void* getMappedPtr() requires MiscBuffer<T> { return ptr; }

		inline VkDescriptorSet getSet() const requires UniformBuffer<T> {
			return _descriptorSet->getSet();
		}

		~Buffer() {
			if (buf != VK_NULL_HANDLE) {
				vkDestroyBuffer(device.device(), buf, nullptr);
			}
		}

	private:
		VkBuffer buf = VK_NULL_HANDLE;
		size_t count = 0;
		void* ptr = nullptr;
		std::optional<DescriptorSet> _descriptorSet;
		Device& device;
	};

}