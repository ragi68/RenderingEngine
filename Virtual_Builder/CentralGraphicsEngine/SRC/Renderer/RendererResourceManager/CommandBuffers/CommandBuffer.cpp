#include "CommandBuffer.h"

namespace VBuild {
	commandbuffer::commandbuffer(VkDevice device, VkCommandPool commandpool,
		VkCommandBufferLevel level) : _device(device), _commandpool(commandpool) {

		VkCommandBufferAllocateInfo allocInfo{};
		allocInfo.commandPool = commandpool;
		allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
		allocInfo.commandBufferCount = 1;
		allocInfo.level = level;

		if (vkAllocateCommandBuffers(_device, &allocInfo, &_commandbuffer) != VK_SUCCESS)
			throw std::runtime_error("failed to create command buffer");

	}

	void commandbuffer::bindVertexBuffer(VkBuffer buf)
	{
		VkDeviceSize offset = 0;
		vkCmdBindVertexBuffers(_commandbuffer, 0, 1, &buf, &offset);
	}

	void commandbuffer::begin() {
		VkCommandBufferBeginInfo beginInfo{};
		beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;

		if (vkBeginCommandBuffer(_commandbuffer, &beginInfo) != VK_SUCCESS)
			throw std::runtime_error("failed to begin command buffer");
	}

	void commandbuffer::renderpassBegin(VkFramebuffer f, VkRenderPass p, VkExtent2D e)
	{
		VkRenderPassBeginInfo renderPassInfo{};
		renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
		renderPassInfo.renderPass = p;
		renderPassInfo.framebuffer = f;
		renderPassInfo.renderArea.offset = { 0, 0 };
		renderPassInfo.renderArea.extent = e;
		VkClearValue clearValues[3];
		clearValues[0] = { {{0.0f, 0.0f, 0.0f, 1.0f}} };
		clearValues[1].depthStencil = { 1.0f, 0 };
		clearValues[2].color.uint32[0] = 0xFFFFFFFF;

		renderPassInfo.clearValueCount = 3;
		renderPassInfo.pClearValues = clearValues;
		vkCmdBeginRenderPass(_commandbuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
	}

	void commandbuffer::setViewportandScissor(VkExtent2D extent)
	{
		VkViewport viewport{};
		viewport.x = 0.0f;
		viewport.y = 0.0f;
		viewport.width = static_cast<float>(extent.width);
		viewport.height = static_cast<float>(extent.height);
		viewport.minDepth = 0.0f;
		viewport.maxDepth = 1.0f;
		vkCmdSetViewport(_commandbuffer, 0, 1, &viewport);

		VkRect2D scissor{};
		scissor.offset = { 0, 0 };
		scissor.extent = extent;
		vkCmdSetScissor(_commandbuffer, 0, 1, &scissor);
	}

	commandbuffer::~commandbuffer()
	{
		vkFreeCommandBuffers(_device, _commandpool, 1, &_commandbuffer);
	}
}