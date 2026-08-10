#pragma once
#include <vulkan/vulkan.h>
#include "Renderer/Main/Device/Device.h"
#include "MemTypes.h"
namespace VBuild{


	template<MemTypes T>
	class MemAlloc {
	public:
		struct Mem;
		MemAlloc(Device& d) : d(d){}

		Mem allocateMemory(VkMemoryRequirements reqs) {
			uint64_t alignment = (memory._cursor + reqs.alignment -1 ) & ~(reqs.alignment - 1);
			//take mem reqs align to what we have out currently and add in memory
			
			if (memory.memoryBlocks.empty() || alignment + reqs.size > BLOCK_SIZE) {
				VkMemoryPropertyFlags flags;
				if constexpr (T == MemTypes::DEVICE)
					flags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
				else
					flags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

				VkMemoryAllocateInfo info{};
				info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
				info.allocationSize = BLOCK_SIZE;
				info.memoryTypeIndex = d.findMemoryType(reqs.memoryTypeBits, flags);

				VkDeviceMemory mem;
				vkAllocateMemory(d.device(), &info, nullptr, &mem);
				memory.memoryBlocks.push_back(mem);
				memory._cursor = 0;
				alignment = 0;

				if constexpr (T == MemTypes::UBO)
					vkMapMemory(d.device(), mem, 0, BLOCK_SIZE, 0, &memory._mappedPtr);
			}

			Mem m{ memory.memoryBlocks.back(), alignment };
			memory._cursor = alignment + reqs.size;
			return m;

		}

		void* getMappedPtr(VkDeviceSize offset) requires (T == MemTypes::UBO) {
			return static_cast<char*>(memory._mappedPtr) + offset;
		}

		~MemAlloc() {
			if constexpr (T == MemTypes::UBO) {
				for (auto& block : memory.memoryBlocks)
					vkUnmapMemory(d.device(), block);
			}
			for (auto& block : memory.memoryBlocks) {
				vkFreeMemory(d.device(), block, nullptr);
			}
		}
		
	private:
		Device& d;
		struct Mem {
			VkDeviceMemory block;
			VkDeviceSize offset;
		};

		struct Memory {
			std::vector<VkDeviceMemory> memoryBlocks;
			uint64_t _cursor = 0;
			void* _mappedPtr = nullptr;
		};

		Memory memory;

		static constexpr VkDeviceSize BLOCK_SIZE =
			(T == MemTypes::DEVICE) ? 64 * 1024 * 1024 : 4 * 1024 * 1024;
	};
}