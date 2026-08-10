#pragma once

#include "EventSystem/Listener.h"
#include "EventSystem/SubEvents.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "CameraData.h"
namespace VBuild {
	class Camera : public Listener {
	public:
		Camera(float aspect) : aspect(aspect) {}

		virtual const char* getName() const override {
			return "Camera";
		}

		virtual const std::vector<events>& getEvents() const override {
			return _events;
		}

		virtual uint32_t getCategory() const override {
			return 0;
		}

		virtual bool onEvent(const Event& e) override {
			switch (e.GetEventType()) {
			case MOUSE_PRESS: {
				_isOrbiting = !_isOrbiting;
				break;
			}
			case MOUSE_MOVE: {
				const auto& event = static_cast<const MouseMoveEvent&>(e);
				deltaX = static_cast<float>(event.getPos().first) - mLastX;
				deltaY = static_cast<float>(event.getPos().second) - mLastY;
				mLastX = static_cast<float>(event.getPos().first);
				mLastY = static_cast<float>(event.getPos().second);
				break;
			}
			case MOUSE_SCROLL: {
				const auto& event = static_cast<const MouseScrollEvent&>(e);
				distance = glm::clamp(distance - (float)event.getYOffset() * 0.5f, 1.0f, 50.0f);
				break;
			}
			case WINDOW_RESIZE: {
				const auto& event = static_cast<const WindowResizeEvent&>(e);
				setAspect(event.getSize().first / event.getSize().second);
			}
			}
			return true;
		}

		virtual bool onUpdate() override {
			if (_isOrbiting) {
				yaw += deltaX * sensitivity;
				pitch += deltaY * sensitivity;
				pitch = glm::clamp(pitch, -89.0f, 89.0f);
			}
			deltaX = 0.0f;
			deltaY = 0.0f;
			return true;
		}

		glm::mat4 getProjection() const {
			auto proj = glm::perspective(glm::radians(fov), aspect, 0.1f, 100.0f);
			proj[1][1] *= -1;
			return proj;
		}

		glm::mat4 getView() const {
			float x = distance * cos(glm::radians(pitch)) * cos(glm::radians(yaw));
			float y = distance * sin(glm::radians(pitch));
			float z = distance * cos(glm::radians(pitch)) * sin(glm::radians(yaw));

			glm::vec3 position = target + glm::vec3(x, y, z);
			return glm::lookAt(position, target, glm::vec3(0.0f, 1.0f, 0.0f));
		}

		CameraData getCamData() const {
			return { getView(), getProjection() };
		}

		void setAspect(const float newAspect) {
			aspect = newAspect;
		}


	private:

		const std::vector<events> _events = {
			events::KEY_PRESS,
			events::KEY_HOLD,
			events::MOUSE_MOVE,
			events::MOUSE_PRESS,
			events::MOUSE_SCROLL,
			events::WINDOW_RESIZE
		};

		bool _isOrbiting = false;
		float yaw = 0.0f;
		float pitch = 0.0f;
		float distance = 3.0f;
		glm::vec3 target = glm::vec3(0.0f);
		float sensitivity = 0.3f;
		float fov = 45.0f;
		float aspect = 0.0f;

		float mLastX = 0.0f;
		float mLastY = 0.0f;
		float deltaX = 0.0f;
		float deltaY = 0.0f;


	};
}