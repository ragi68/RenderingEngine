#include "Application.h"


namespace VBuild {
	Application::Application(uint32_t h, uint32_t w) : h(h), w(w){}

	void Application::StartUp()
	{
		Window* win = Window::generateWindow(w, h);
		window = std::unique_ptr<Window>(win);
		
		e_sys = &EventSystem::getInstance();
		Renderer* l1 = new Renderer(*window.get());
		e_sys->registerListener(std::unique_ptr<Listener>(l1));
		Camera* l2 = new Camera(800.0f / 600.0f);
		e_sys->registerListener(std::unique_ptr<Listener>(l2));

		_rend = l1;
		_cam = l2;

		_sceneManager = new SceneManager(*_rend);

		std::vector<Vertex> cubeVerts = {
	  {{-0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}},  // 0 back-bottom-left
	  {{ 0.5f, -0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}},  // 1 back-bottom-right
	  {{ 0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, 1.0f}},  // 2 back-top-right
	  {{-0.5f,  0.5f, -0.5f}, {1.0f, 1.0f, 0.0f}},  // 3 back-top-left
	  {{-0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 1.0f}},  // 4 front-bottom-left
	  {{ 0.5f, -0.5f,  0.5f}, {0.0f, 1.0f, 1.0f}},  // 5 front-bottom-right
	  {{ 0.5f,  0.5f,  0.5f}, {1.0f, 1.0f, 1.0f}},  // 6 front-top-right
	  {{-0.5f,  0.5f,  0.5f}, {0.0f, 0.0f, 0.0f}},  // 7 front-top-left
		};

		std::vector<uint32_t> cubeIndices = {
	  0, 2, 1,  2, 0, 3,  // back face
	  4, 5, 6,  6, 7, 4,  // front face
	  3, 6, 2,  3, 7, 6,  // top face
	  0, 1, 5,  5, 4, 0,  // bottom face
	  0, 7, 3,  0, 4, 7,  // left face
	  1, 2, 6,  6, 5, 1,  // right face
		};
		GeometryHandle h1 = _sceneManager->registerGeometry(cubeVerts, cubeIndices);
		
		for (int i = 1; i < 100; i++) {
			glm::mat4 t = glm::translate(glm::mat4(1.0f), glm::vec3(i * 1.5f, 0.0f, 0.0f));
			_sceneManager->addObject(h1, t);
		}


	
	}

	void Application::RunApp()
	{
		while (true) {
			window->updateWindow();
			e_sys->dispatch();
			
			_sceneManager->update(_cam->getCamData());

			for (const auto& listener : e_sys->getStack()) {
				listener->onUpdate();
			}

		}
	}

	void Application::ShutDown()
	{
		window.reset();
	}


}