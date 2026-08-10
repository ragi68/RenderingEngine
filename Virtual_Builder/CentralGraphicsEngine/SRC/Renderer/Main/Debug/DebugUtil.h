#pragma once
#include <vulkan/vulkan.h>
#include <iostream>

namespace VBuild {
	class DebugUtil {
	public:
		DebugUtil( VkInstance inst);
		VkResult CreateDebugMessenger();
		~DebugUtil();
	private:
		VkInstance _vkInst = VK_NULL_HANDLE;

		/*
		* to be expanded with better logging.
		*/
		VkDebugUtilsMessengerEXT _messenger = VK_NULL_HANDLE;
		static VKAPI_ATTR VkBool32 VKAPI_CALL debugCallback(
			VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
			VkDebugUtilsMessageTypeFlagsEXT messageType,
			const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
			void* pUserData) {
			std::cerr << "Validation layer: " << pCallbackData->pMessage << std::endl;
			return VK_FALSE;
		}
	};
};