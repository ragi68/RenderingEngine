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
		
		GeometryHandle h1 = _sceneManager->registerGeometry(cubeVerts, cubeIndices);
		
		for (int i = 1; i <= 100; i++) {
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