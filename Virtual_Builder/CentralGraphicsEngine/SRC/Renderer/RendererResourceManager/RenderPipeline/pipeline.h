#pragma once
#include <vulkan/vulkan.h>
#include <vector>
#include "pipelinedescription.h"
#include "Renderer/Main/Device/Device.h"
#include "renderpass.h"
#include "Renderer/BufferResourceManager/VertexBuffer/vertex.h"

namespace VBuild {
	class Pipeline {
	public:
        Pipeline() = default;
		Pipeline(Device& device, Renderpass& renderpass, const PipelineDescription& desc);

        Pipeline(const Pipeline&) = delete;
        Pipeline& operator=(const Pipeline&) = delete;

		inline VkPipeline getPipeline() const { return _graphicsPipeline; }
        inline VkPipelineLayout getLayout() const { return _pipelineLayout; }
		
        inline ~Pipeline() { destroy(); }
	private:
		void destroy();
		VkPipelineLayout _pipelineLayout = VK_NULL_HANDLE;
		VkPipeline _graphicsPipeline = VK_NULL_HANDLE;
        Device& device;

	};
}