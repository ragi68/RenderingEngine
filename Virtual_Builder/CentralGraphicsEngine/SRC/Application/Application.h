#pragma once
#include "EventSystem/EventSystem.h"  
#include "Window/Window.h" 
#include "Renderer/Renderer.h"
#include "Camera/Camera.h" 
#include "SceneManager/SceneManager.h"


/*
 TO DO: Make a Scene Manager to get rid of the vertecies in the application class and then fix UBO descriptor pool bug. Link IMGUI for dev tool.
*/
namespace VBuild {  
	class Application {  
	public:  
		Application(uint32_t h, uint32_t w);  
		~Application() = default;  

		void StartUp();  
		void RunApp();  
		void ShutDown();  

		inline static Application& getApp() { return *app; }  

	private:  
		static Application* app;  
		std::unique_ptr<Window> window;  
		EventSystem* e_sys;
		SceneManager* _sceneManager;

		Camera* _cam = nullptr;
		Renderer* _rend = nullptr;

		int h;  
		int w;  
	};  
}
