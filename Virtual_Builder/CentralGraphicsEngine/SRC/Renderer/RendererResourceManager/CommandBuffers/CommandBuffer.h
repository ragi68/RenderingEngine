#pragma once

//refactor for 1-buffer usage
#include <vulkan/vulkan.h>
#include <iostream>
#include <vector>
namespace VBuild {
	class commandbuffer {
	public:
		commandbuffer() = default;
		commandbuffer(VkDevice device, VkCommandPool commandpool, VkCommandBufferLevel level);
		inline const VkCommandBuffer getCommandBuffer() const { return _commandbuffer; };
		inline void reset() const { vkResetCommandBuffer(_commandbuffer, 0);}
		inline void bindPipeline(VkPipeline pipeline) const {
			vkCmdBindPipeline(_commandbuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
		}
		void bindVertexBuffer(VkBuffer buf);
		inline void bindDescriptorSet(VkPipelineLayout layout, VkDescriptorSet set) {
			vkCmdBindDescriptorSets(_commandbuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &set, 0, nullptr);
		}
		inline void bindIndexBuffer(VkBuffer buf) {
			VkDeviceSize offset = 0;
			vkCmdBindIndexBuffer(_commandbuffer, buf, offset, VK_INDEX_TYPE_UINT32);
		}

		inline void pushConstants(VkShaderStageFlags flags, VkPipelineLayout layout, uint32_t offset, const void* vals) {
			vkCmdPushConstants(_commandbuffer, layout, flags, offset, sizeof(uint32_t), vals);
		}
	
		void begin();
		void renderpassBegin(VkFramebuffer f, VkRenderPass p, VkExtent2D e);
		void setViewportandScissor(VkExtent2D extent);

		~commandbuffer();

	private:
		VkDevice _device;
		VkCommandBuffer _commandbuffer;
		VkCommandPool _commandpool;
	};
}