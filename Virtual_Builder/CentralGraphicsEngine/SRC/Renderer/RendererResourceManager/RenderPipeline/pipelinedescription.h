#pragma once
#include <vulkan/vulkan.h>
#include "ShaderModule.h"
#include "Renderer/BufferResourceManager/UniformBuffer/DescriptorSet.h"

namespace VBuild {
	struct PipelineDescription {
		uint32_t subpass = 0;

		ShaderModule* vertModule;
		ShaderModule* fragModule;

		VkDescriptorSetLayout layoutSet = VK_NULL_HANDLE;

		std::vector<VkDynamicState> dynamicState = {
			VK_DYNAMIC_STATE_VIEWPORT,
			VK_DYNAMIC_STATE_SCISSOR
		};
		bool depthTest = true;

		bool enablePushConstants = true;
		VkPushConstantRange pushConstants{};

	};
}