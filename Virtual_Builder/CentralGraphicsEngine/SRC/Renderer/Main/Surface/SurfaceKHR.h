#pragma once
#ifdef USING_GLFW
#define VK_USE_PLATFORM_WIN32_KHR
#endif
#include <vulkan/vulkan.h>
#include <Windows.h>
#include <iostream>

namespace VBuild {
	class SurfaceKHR {
	public:
		virtual ~SurfaceKHR() = default;
		virtual VkSurfaceKHR createSurface(const VkInstance inst) = 0;
		virtual VkSurfaceKHR getSurface() const = 0;
		static std::unique_ptr<SurfaceKHR> createPlatformSurface(void* win );
	};

	class Win32SurfaceKHR : public SurfaceKHR {
	public:
		Win32SurfaceKHR(HWND hwnd, HINSTANCE hinstance) : _hwnd(hwnd), _hinstance(hinstance) {};
		VkSurfaceKHR createSurface(const VkInstance inst) override;
		~Win32SurfaceKHR() override;
		inline VkSurfaceKHR getSurface() const override { return _surface;  }

	private:
		VkSurfaceKHR _surface = VK_NULL_HANDLE;
		HWND _hwnd = nullptr;
		HINSTANCE _hinstance = nullptr;

		VkInstance _vkInst = VK_NULL_HANDLE;

	};
	
}

