#include "WindowAbstraction.h"
#include "Window.h"

#ifdef USING_SDL
	VBuild::Window* VBuild::Window::generateWindow(int width, int height) {
		return new SDLWindow(width, height);
	}
#else
	#ifdef USING_GLFW
		VBuild::Window* VBuild::Window::generateWindow(int width, int height) {
			return new GLFW_Win(width, height);
		}
	#endif
#endif