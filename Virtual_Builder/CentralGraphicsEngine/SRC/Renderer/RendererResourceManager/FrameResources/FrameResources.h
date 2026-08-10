#pragma once
#include "Renderer/Main/Device/Device.h"
#include "Renderer/RendererResourceManager/CommandBuffers/CommandBuffer.h"
#include "Renderer/RendererResourceManager/CommandPools/CommandPool.h"
#include "Renderer/RendererResourceManager/Synchronization/semaphore.h"
#include "Renderer/RendererResourceManager/Synchronization/fence.h"

namespace VBuild {
	struct FrameResource {
		commandpool commandPool;
		commandbuffer commandBuffer;
		semaphore imageSemaphore;
		semaphore renderSemaphore;
		fence fence;

		FrameResource() = default;

		FrameResource(Device& device)
			: commandPool(device.device(), device.graphicsQueueFamily())
			, commandBuffer(device.device(), commandPool.getCommandPool(), VK_COMMAND_BUFFER_LEVEL_PRIMARY)
			, imageSemaphore(device.device())
			, renderSemaphore(device.device())
			, fence(device.device())
		{};

		FrameResource(const FrameResource&) = delete;
		FrameResource& operator=(const FrameResource&) = delete;

		FrameResource(FrameResource&&) noexcept = default;
		FrameResource& operator=(FrameResource&&) noexcept = default;


	};
}