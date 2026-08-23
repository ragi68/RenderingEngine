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
	};  
}
