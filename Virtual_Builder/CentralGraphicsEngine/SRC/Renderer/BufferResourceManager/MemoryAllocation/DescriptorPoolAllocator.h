#pragma once
#include "Renderer/Main/Device/Device.h"
#include <vector>
namespace VBuild {

	#define DescriptorSetLayout VkDescriptorSetLayout
	#define Pool VkDescriptorPool 
	class DescriptorPoolAllocator {
	public:
		DescriptorPoolAllocator(Device& d) : _d(d){
			VkDescriptorSetLayoutBinding binding{};
			binding.binding = 0;
			binding.descriptorCount = 1;
			binding.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
			binding.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;

			VkDescriptorSetLayoutCreateInfo descLayoutInfo{};
			descLayoutInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
			descLayoutInfo.bindingCount = 1;
			descLayoutInfo.pBindings = &binding;

			vkCreateDescriptorSetLayout(_d.device(), &descLayoutInfo, nullptr, &_uboLayout);
		}

		Pool allocateFromPool() {
			if (curr_pool_set >= SETS_PER_POOL) {
				curr_pool++;
				curr_pool_set = 0;
			}

			if (curr_pool == _pools.size()) {
				for (uint32_t i = 0; i < add_next; i++) {
					VkDescriptorPoolSize poolSize{};
					poolSize.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
					poolSize.descriptorCount = SETS_PER_POOL;

					VkDescriptorPoolCreateInfo poolInfo{};
					poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
					poolInfo.poolSizeCount = 1;
					poolInfo.pPoolSizes = &poolSize;
					poolInfo.maxSets = SETS_PER_POOL;

					VkDescriptorPool newPool;
					vkCreateDescriptorPool(_d.device(), &poolInfo, nullptr, &newPool);
					_pools.push_back(newPool);
				}

				add_next = preload_next;
				preload_next *= 2;
			}

			curr_pool_set++;
			return _pools[curr_pool];
		}

		inline DescriptorSetLayout& getUBOLayout() { return _uboLayout; }

		~DescriptorPoolAllocator() {
			for (auto& pool : _pools)
				vkDestroyDescriptorPool(_d.device(), pool, nullptr);
			vkDestroyDescriptorSetLayout(_d.device(), _uboLayout, nullptr);
		}
	private:
		Device& _d;

		std::vector<VkDescriptorPool> _pools;
		uint32_t curr_pool_set = 0;
		uint32_t curr_pool = 0;
		uint32_t add_next = 1;
		uint32_t preload_next = 1;

		static constexpr uint32_t SETS_PER_POOL = 64;



		DescriptorSetLayout _uboLayout;


	};

}