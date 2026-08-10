#pragma once
#define WIN32_LEAN_AND_MEAN
/*
* add in event handling abstraction
*/
namespace VBuild {
	class Window {
	public:
		Window() {};
		virtual ~Window() {};

		virtual unsigned int getWidth() const = 0;
		virtual unsigned int getHeight() const = 0;

		virtual void updateWindow() = 0;
		virtual void* getWindowPointer() const = 0;

		static Window* generateWindow(int width, int height);
	};
}