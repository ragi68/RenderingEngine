#pragma once
#include <vector>
#include "Window/Window.h"
#include "Renderer/Main/Surface/SurfaceKHR.h"
#include "RenderPipeline/Swapchain/swapchain.h"
#include "FrameResources/framebuffer.h"
#include "RenderPipeline/renderpass.h"
#include "RenderPipeline/pipeline.h"
#include "FrameResources/FrameResources.h"
#include "RenderPipeline/pipelinedescription.h"


namespace VBuild {
	class RenderResourceManager {
	public:
		RenderResourceManager(Device& device, SurfaceKHR& surface, Window& window, PipelineDescription desc);
		~RenderResourceManager() = default;

		RenderResourceManager(const RenderResourceManager&) = delete;
		RenderResourceManager& operator=(const RenderResourceManager&) = delete;

		void createFrameResources();
		void recreateSwapchainResources();

		inline Swapchain& getSwapchain() { return _swapchain; }
		inline const framebuffer& getFramebuffer() const { return _framebuffer; }
		inline Renderpass& getRenderpass() { return _renderPass; }
		inline const Pipeline& getPipeline() const { return _pipeline; }
		std::vector<FrameResource>& getFramesInFlight() { return _frames_in_flight; }
		inline const int getFlightFramesCount() { return FRAMES_IN_FLIGHT; }

	private:

		//base
		Device& _device;
		SurfaceKHR& _surface;
		Window& _window;

		//lifetime objects
		Swapchain _swapchain;
		Renderpass _renderPass;
		Pipeline _pipeline;
		framebuffer _framebuffer;

		//frame resource(lifetime)
		const int FRAMES_IN_FLIGHT = 2;
		std::vector<FrameResource> _frames_in_flight;
		uint32_t current_frame = 0;
		
	};
}