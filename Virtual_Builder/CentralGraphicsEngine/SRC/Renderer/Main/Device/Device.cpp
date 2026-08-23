#include "Device.h"

namespace VBuild {
	Device::Device(VkInstance inst, VkSurfaceKHR surface)
		: _vkInst(inst), _surface(surface) {

		uint32_t numDevices;
		vkEnumeratePhysicalDevices(_vkInst, &numDevices, nullptr);

		std::vector<VkPhysicalDevice> pDevices(numDevices);
		vkEnumeratePhysicalDevices(_vkInst, &numDevices, pDevices.data());

		for (const auto& device : pDevices) {
			VkPhysicalDeviceProperties deviceProperties;
			VkPhysicalDeviceFeatures deviceFeatures;
			vkGetPhysicalDeviceProperties(device, &deviceProperties);
			vkGetPhysicalDeviceFeatures(device, &deviceFeatures);

			if (deviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
				_physicalDevice = device;
				break;
			}

			if (deviceFeatures.independentBlend != VK_TRUE) std::cout << "independent blend not available";
		}

		QueueFamilyIndices indices;

		uint32_t queueCount;
		vkGetPhysicalDeviceQueueFamilyProperties(_physicalDevice, &queueCount, nullptr);

		std::vector<VkQueueFamilyProperties> properties(queueCount);
		vkGetPhysicalDeviceQueueFamilyProperties(_physicalDevice, &queueCount, properties.data());

		for (uint32_t i = 0; i < properties.size(); i++) {
			VkBool32 supported;
			if (properties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) indices._gIndex = i;
			vkGetPhysicalDeviceSurfaceSupportKHR(_physicalDevice, i, _surface, &supported);
			if (supported) indices._pIndex = i;
			if (indices._hasValue()) break;
		}

		float priority = 1.0f;
		std::set<uint32_t> uniqueQueueFamily = { indices._gIndex.value(), indices._pIndex.value() };
		std::vector<VkDeviceQueueCreateInfo> queueInfos;
		for (const auto& queue : uniqueQueueFamily) {
			VkDeviceQueueCreateInfo queueInfo{};
			queueInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
			queueInfo.queueFamilyIndex = queue;
			queueInfo.queueCount = 1;
			queueInfo.pQueuePriorities = &priority;
			queueInfos.push_back(queueInfo);
		}

		VkPhysicalDeviceFeatures pFeatures{};
		pFeatures.independentBlend = VK_TRUE;

		VkDeviceCreateInfo lDeviceInfo{};
		lDeviceInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
		lDeviceInfo.pQueueCreateInfos = queueInfos.data();
		lDeviceInfo.queueCreateInfoCount = static_cast<uint32_t>(queueInfos.size());
		lDeviceInfo.pEnabledFeatures = &pFeatures;

		uint32_t dev_extension_count;
		vkEnumerateDeviceExtensionProperties(_physicalDevice, nullptr, &dev_extension_count, nullptr);

		std::vector<VkExtensionProperties> ex_properties(dev_extension_count);
		vkEnumerateDeviceExtensionProperties(_physicalDevice, nullptr, &dev_extension_count, ex_properties.data());

		std::set<std::string> req_ex = { _device_extensions.begin(), _device_extensions.end() };
		for (const auto& ex : ex_properties) {
			req_ex.erase(ex.extensionName);
		}
		if (!req_ex.empty()) throw std::runtime_error("Required GPU extensions not found.");


		lDeviceInfo.enabledExtensionCount = static_cast<uint32_t>(_device_extensions.size());
		lDeviceInfo.ppEnabledExtensionNames = _device_extensions.data();

		if (vkCreateDevice(_physicalDevice, &lDeviceInfo, nullptr, &_device) != VK_SUCCESS) {
			throw std::runtime_error("Logical device failed!");
		}

		vkGetDeviceQueue(_device, indices._gIndex.value(), 0, &_graphicsQueue);
		vkGetDeviceQueue(_device, indices._pIndex.value(), 0, &_presentationQueue);
		
		_graphicFamily = indices._gIndex.value();
		_presentationFamily = indices._pIndex.value();
	}

	uint32_t Device::findMemoryType(uint32_t filter, VkMemoryPropertyFlags properties)
	{
		VkPhysicalDeviceMemoryProperties memProperties;
		vkGetPhysicalDeviceMemoryProperties(_physicalDevice, &memProperties);

		for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
			if ((filter & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties) {
				return i;
			}
		}
		throw std::runtime_error("No suitable memory found.");
	}

	Device::~Device() {
		vkDestroyDevice(_device, nullptr);
	}
}