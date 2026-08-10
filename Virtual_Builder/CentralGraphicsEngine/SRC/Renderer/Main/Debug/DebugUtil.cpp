#include "DebugUtil.h"
namespace VBuild {
	DebugUtil::DebugUtil( VkInstance inst) : _vkInst(inst) {};

	VkResult DebugUtil::CreateDebugMessenger() {
		VkDebugUtilsMessengerCreateInfoEXT debugInfo{};
		debugInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
		debugInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
			VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
			VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
		debugInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
			VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
			VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
		debugInfo.pfnUserCallback = debugCallback;
		debugInfo.pUserData = nullptr;

		auto func = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(_vkInst, "vkCreateDebugUtilsMessengerEXT");
		if (!func) return VK_ERROR_EXTENSION_NOT_PRESENT;

		return func(_vkInst, &debugInfo, nullptr, &_messenger);

	}

	DebugUtil::~DebugUtil() {
		if (_messenger == VK_NULL_HANDLE) return;
		auto func = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(_vkInst, "vkDestroyDebugUtilsMessengerEXT");
		if (func) func(_vkInst, _messenger, nullptr);
	}
};