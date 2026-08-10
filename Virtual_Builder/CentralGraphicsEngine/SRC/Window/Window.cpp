
#include "Window.h"
#include <iostream>

#ifdef USING_GLFW
#include "EventSystem/Event.h"
#include "EventSystem/SubEvents.h"
#include "EventSystem/EventSystem.h"
#endif


#ifdef _DEBUG
#define DEBUG true
#define ERR(x) throw std::runtime_error(x)
#else 
#define DEBUG false
#endif




namespace VBuild {

	GLFW_Win::GLFW_Win(const int width, const int height) {
		init(width, height);
	}

	GLFW_Win::~GLFW_Win() {
		glfwDestroyWindow(win);
		glfwTerminate();
	}

	void GLFW_Win::init(int width, int height) {
		int init = glfwInit();
		if (init < 1) { 
			std::cout << glfwGetError(NULL);
			return;
		}

		glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
		glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
		win = glfwCreateWindow(width, height, "GLFW-based window", NULL, NULL);


		glfwSetKeyCallback(win, [](GLFWwindow*, KEY_PARAMS) {
			//std::unique_ptr<Event> newEv;
			//double keyTime;
			switch (action) {
				case GLFW_PRESS: {
					EventSystem::getInstance().addEventToQueue(std::make_unique<KeyPressEvent>(keycode, mods));
					break;
				}
				case GLFW_RELEASE: {
					EventSystem::getInstance().addEventToQueue(std::make_unique<KeyReleaseEvent>(keycode));
					break;
				}
				case GLFW_REPEAT: {
					EventSystem::getInstance().addEventToQueue(std::make_unique<KeyHoldEvent>(keycode));
					break;
				}
			}

		});

		glfwSetCursorPosCallback(win, [](GLFWwindow* win, double x_pos, double y_pos) {
			EventSystem::getInstance().addEventToQueue(std::make_unique<MouseMoveEvent>(x_pos, y_pos));
		});

		glfwSetMouseButtonCallback(win, [](GLFWwindow* win, MOUSE_BUTTON_PARAMS) {
			EventSystem::getInstance().addEventToQueue(std::make_unique<MousePressEvent>(button));
		});

		glfwSetScrollCallback(win, [](GLFWwindow*, double, double yOffset) {
			EventSystem::getInstance().addEventToQueue(std::make_unique<MouseScrollEvent>(yOffset));
		});

		glfwSetCharCallback(win, [](GLFWwindow* win, CHAR_PARAMS) {
			//std::cout << static_cast<char>(codepoint);
		});

		glfwSetWindowSizeCallback(win, [](GLFWwindow* win, int width, int height) {
			EventSystem::getInstance().addEventToQueue(std::make_unique<WindowResizeEvent>(width, height));
		});
		
	}

	void GLFW_Win::updateWindow() {
		glfwPollEvents();
	}

}