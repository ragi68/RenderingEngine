#pragma once
#define SDL_MAIN_HANDLED
#include "WindowAbstraction.h"
#include <SDL2/SDL.h>
#include <GLFW/glfw3.h>
#include <vulkan/vulkan.h>

namespace VBuild {
	class SDLWindow : public Window {
	public:

		SDLWindow(const int width, const int height);
		virtual ~SDLWindow();

		inline unsigned int getHeight() const override {return height;}

		inline unsigned int getWidth() const override {return width;}
		
		inline void* getWindowPointer() const override {return win;}

		void updateWindow() override;
		
		inline void* getSurface() {return surface;}
	private:
		virtual void init(int width, int height);

	private:
		SDL_Window* win;
		SDL_Surface* surface;
		unsigned int height;
		unsigned int width;
	};


	class GLFW_Win : public Window {
	public:

		GLFW_Win(const int width, const int height);
		virtual ~GLFW_Win();

		inline unsigned int getWidth() const override {return width;}

		inline unsigned int getHeight() const override {return height;}

		inline void* getWindowPointer() const override {return win;}

		void updateWindow() override;

	private:
		void init(int width, int height);

	private:

	private:
		GLFWwindow* win;
		unsigned int height;
		unsigned int width; 


	};
}