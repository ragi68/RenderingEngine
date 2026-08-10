#pragma once
#include <vulkan/vulkan.h>
#include <optional>
#include <vector>
#include <set>
#include <string>
#include <iostream>

namespace VBuild {
	class Device {
	public:
		Device(VkInstance inst, VkSurfaceKHR surface);

		inline VkPhysicalDevice physicalDevice() const { return _physicalDevice; };
		inline VkDevice device() const { return _device; };

		inline VkQueue graphicsQueue() const { return _graphicsQueue; }
		inline uint32_t graphicsQueueFamily() const { return _graphicFamily; }

		inline VkQueue presentationQueue() const { return _presentationQueue; }
		inline uint32_t presentationQueueFamily() const { return _presentationFamily; }

		uint32_t findMemoryType(uint32_t filter, VkMemoryPropertyFlags properties);

		Device(const Device&) = delete;
		Device& operator=(const Device&) = delete;

		Device(Device&& other) = delete;
		Device& operator=(Device&& other) = delete;

		~Device();

	private:
		VkInstance _vkInst = VK_NULL_HANDLE;
		VkSurfaceKHR _surface = VK_NULL_HANDLE;

		VkPhysicalDevice _physicalDevice = VK_NULL_HANDLE;
		VkDevice _device = VK_NULL_HANDLE;

		uint32_t _graphicFamily;
		uint32_t _presentationFamily;

		VkQueue _graphicsQueue = VK_NULL_HANDLE;
		VkQueue _presentationQueue = VK_NULL_HANDLE;

		struct QueueFamilyIndices {
			std::optional<uint32_t> _gIndex;
			std::optional<uint32_t> _pIndex;

			bool _hasValue() {
				return _gIndex.has_value() && _pIndex.has_value();
			}
		};

		const std::vector<const char*> _device_extensions = {
			VK_KHR_SWAPCHAIN_EXTENSION_NAME
		};

	};
}