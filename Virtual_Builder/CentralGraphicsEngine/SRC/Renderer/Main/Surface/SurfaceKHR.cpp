#include "SurfaceKHR.h"
#ifdef USING_GLFW
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#endif

namespace VBuild {

#ifdef _WIN32
	std::unique_ptr<SurfaceKHR> SurfaceKHR::createPlatformSurface(void* win) {
		return std::make_unique<Win32SurfaceKHR> (glfwGetWin32Window(static_cast<GLFWwindow*>(win)), GetModuleHandle(nullptr));
	}

	VkSurfaceKHR Win32SurfaceKHR::createSurface(const VkInstance inst) {
		_vkInst = inst;
		VkWin32SurfaceCreateInfoKHR surfaceInfo{};
		surfaceInfo.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
		surfaceInfo.hwnd = _hwnd;
		surfaceInfo.hinstance = _hinstance;

		if (vkCreateWin32SurfaceKHR(inst, &surfaceInfo, nullptr, &_surface) != VK_SUCCESS)
			throw std::runtime_error("surface creation error");

		return _surface;
	}

	Win32SurfaceKHR::~Win32SurfaceKHR() {
		if (_surface == VK_NULL_HANDLE) return;
		vkDestroySurfaceKHR(_vkInst, _surface, nullptr);
	}
#endif


}