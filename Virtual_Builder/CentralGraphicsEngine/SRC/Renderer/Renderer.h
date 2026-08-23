#pragma once
#include "RenderInclude.h"
#include <set>
#include <algorithm>
#include "Renderer/BufferResourceManager/BufferResourceManager.h"
#include "Camera/CameraData.h"
#include "RenderInterface/DrawList.h"
#include "EventSystem/SubEvents.h"

#ifdef USING_GLFW
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

#endif

namespace VBuild {
	class Renderer : public Listener {
	public:
		Renderer(Window& window);
		virtual const char* getName() const override {
			return "Renderer";
		}

		virtual const std::vector<events>& getEvents() const override {
			return _events;
		}

		virtual uint32_t getCategory() const override {
			return 0;
		}

		virtual bool onEvent(const Event& e) override {
			if (e.GetEventType() == events::MOUSE_MOVE) {
				const auto& event = static_cast<const MouseMoveEvent&>(e);
				mousePos = event.getPos();
			}
			else if (e.GetEventType() == events::MOUSE_PRESS) {
				const auto& event = static_cast<const MousePressEvent&>(e);
				if (event.getButton() == 0 && pickedID != 0xFFFFFFFF) std::cout << pickedID;
			}
			return true;
		}

		virtual bool onUpdate() override {
			current_frame = (current_frame + 1) % manager.get()->getFlightFramesCount();
			return true;
		}

		GeometryHandle registerGeometry(const std::vector<Vertex>& vertecies, const std::vector<uint32_t>& indices) {
			GeometryHandle geometry;
			geometry.obj.vertexID = bufManager->createVertexBuffer(vertecies);
			geometry.obj.indexID = bufManager->createIndexBuffer(indices);
			return geometry;
		}

		void submitDrawCommands(const drawList& list, const CameraData& camData) {
			for (const auto& cmd : list) {
				MVP mvp{};
				mvp.view = camData.view;
				mvp.proj = camData.proj;
				mvp.model = cmd.model;
				bufManager->updateUniformBuffer(cmd.uboID, mvp);
			}

			draw(list);
		}

		std::unique_ptr<BufferResourceManager>& getBufResourceManager() {
			return bufManager;
		}
		~Renderer();

	private:

		void init_Vulkan();
		void draw(const drawList& list);
		void recordCommandBuffer(const drawList& list, FrameResource& frame, uint32_t imageIndex);

	private:
		Window& win;

		VkInstance _instance;

		std::optional<DebugUtil> _debug;
		std::unique_ptr<SurfaceKHR> _surfaceKHR;
		std::optional<Device> _devices;
		
		
		std::unique_ptr<RenderResourceManager> manager;
		std::unique_ptr<BufferResourceManager> bufManager;

		const std::vector<const char*> _validation_layers = {
			"VK_LAYER_KHRONOS_validation"
		};

		const std::vector<events> _events = {
			events::MOUSE_PRESS,
			events::KEY_RELEASE,
			events::WINDOW_RESIZE,
			events::MOUSE_MOVE
		};

		std::pair<double, double> mousePos;

		const int FRAMES_IN_FLIGHT = 2;
		uint32_t current_frame = 0;
		
		uint32_t pickedID;

	};
}