
#include "swapchain.h"
#ifdef USING_GLFW
#include "GLFW/glfw3.h"
#endif
#include <algorithm>
namespace VBuild {
	Swapchain::Swapchain(Device& device, SurfaceKHR& surface, void* win) : _device(device), _surface(surface)  {
		createSwapchain(_device, _surface, win);
		createImageViews();
	}

	void Swapchain::createImageViews()
	{
		_imageViews.clear();
		_swapchainImages.clear();

		uint32_t scImageSize;
		vkGetSwapchainImagesKHR(_device.device(), _swapchain, &scImageSize, nullptr);

		_swapchainImages.resize(scImageSize);
		vkGetSwapchainImagesKHR(_device.device(), _swapchain,
			&scImageSize, _swapchainImages.data());


		_imageViews.resize(_swapchainImages.size());
		for (size_t i = 0; i < _imageViews.size(); i++) {
			VkImageViewCreateInfo imageViewInfo{};
			imageViewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
			imageViewInfo.image = _swapchainImages[i];
			imageViewInfo.format = _surfaceFormat.format;
			imageViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
			imageViewInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
			imageViewInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
			imageViewInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
			imageViewInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
			imageViewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			imageViewInfo.subresourceRange.baseMipLevel = 0;
			imageViewInfo.subresourceRange.levelCount = 1;
			imageViewInfo.subresourceRange.baseArrayLayer = 0;
			imageViewInfo.subresourceRange.layerCount = 1;

			if (vkCreateImageView(_device.device(), &imageViewInfo, nullptr, &_imageViews[i]) != VK_SUCCESS) {
				throw std::runtime_error("Image View failed to get created");
			}
		}
	}

	void Swapchain::createSwapchain(Device& devices, SurfaceKHR& surface, void* win)
	{
		SwapChainDetails details;
		vkGetPhysicalDeviceSurfaceCapabilitiesKHR(_device.physicalDevice(),
			surface.getSurface(), &details._capabilities);

		uint32_t formatCount;
		vkGetPhysicalDeviceSurfaceFormatsKHR(_device.physicalDevice(),
			surface.getSurface(), &formatCount, nullptr);

		if (formatCount > 0) details._formats.resize(formatCount);
		vkGetPhysicalDeviceSurfaceFormatsKHR(_device.physicalDevice(),
			surface.getSurface(), &formatCount, details._formats.data());

		uint32_t presentCount;
		vkGetPhysicalDeviceSurfacePresentModesKHR(_device.physicalDevice(),
			surface.getSurface(), &presentCount, nullptr);

		if (presentCount > 0) details._presentModes.resize(presentCount);
		vkGetPhysicalDeviceSurfacePresentModesKHR(_device.physicalDevice(),
			surface.getSurface(), &presentCount, details._presentModes.data());

		if (details._formats.empty() || details._presentModes.empty())
			throw std::runtime_error("Surface or Present modes missing.");

		_extent = chooseSwapExtent(details._capabilities, win);
		_surfaceFormat = chooseSwapSurfaceFormat(details._formats);
		_presentMode = chooseSurfacePresentMode(details._presentModes);

		

		VkSwapchainCreateInfoKHR swapchainInfo{};
		swapchainInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
		swapchainInfo.surface = surface.getSurface();
		swapchainInfo.minImageCount = std::min({ details._capabilities.minImageCount + 1 , details._capabilities.maxImageCount });
		swapchainInfo.imageExtent = _extent;
		swapchainInfo.presentMode = _presentMode;
		swapchainInfo.imageFormat = _surfaceFormat.format;
		swapchainInfo.imageArrayLayers = 1;
		swapchainInfo.imageColorSpace = _surfaceFormat.colorSpace;
		swapchainInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

		uint32_t families[] = { _device.graphicsQueueFamily(), _device.presentationQueueFamily() };
		if (_device.graphicsQueueFamily() != _device.presentationQueueFamily()) {
			swapchainInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
			swapchainInfo.queueFamilyIndexCount = 2;
			swapchainInfo.pQueueFamilyIndices = families;
		}
		else {
			swapchainInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
		}

		swapchainInfo.preTransform = details._capabilities.currentTransform;
		swapchainInfo.clipped = VK_TRUE;
		swapchainInfo.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
		swapchainInfo.oldSwapchain = VK_NULL_HANDLE;
		if (_swapchain != VK_NULL_HANDLE) {
			swapchainInfo.oldSwapchain = _swapchain;
			_oldSwapchain = _swapchain;
		}
		

		if (vkCreateSwapchainKHR(_device.device(), &swapchainInfo, nullptr, &_swapchain) != VK_SUCCESS)
			throw std::runtime_error("swapchian failed to initialize");

		if(_oldSwapchain != VK_NULL_HANDLE)
			vkDestroySwapchainKHR(_device.device(), _oldSwapchain, nullptr);

	}

	void Swapchain::destroyImageViews()
	{
		for (auto imageView : _imageViews) {
			vkDestroyImageView(_device.device(), imageView, nullptr);
		}
	}

	VkSurfaceFormatKHR Swapchain::chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR> formats) {
		for (const auto& format : formats) {
			if (format.format == VK_FORMAT_B8G8R8A8_SRGB && format.colorSpace == VK_COLORSPACE_SRGB_NONLINEAR_KHR) {
				return format;
			}
		}

		return formats[0];
	}

	VkPresentModeKHR Swapchain::chooseSurfacePresentMode(const std::vector<VkPresentModeKHR> presentModes) {
		for (const auto& presentMode : presentModes) {
			if (presentMode == VK_PRESENT_MODE_MAILBOX_KHR) return presentMode;
		}

		return VK_PRESENT_MODE_FIFO_KHR;
	}

	VkExtent2D Swapchain::chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, void *win) {\

		if (capabilities.currentExtent.width != std::numeric_limits<uint32_t>::max())
			return capabilities.currentExtent;
		else {
			int width, height;
#ifdef _WIN32
			glfwGetFramebufferSize(static_cast<GLFWwindow*>(win), &width, &height);
#endif
			
			VkExtent2D extent{
				static_cast<uint32_t>(width),
				static_cast<uint32_t>(height)
			};

			extent.width = std::clamp(extent.width, capabilities.minImageExtent.width, capabilities.maxImageExtent.width);
			extent.height = std::clamp(extent.height, capabilities.minImageExtent.height, capabilities.maxImageExtent.height);

			return extent;
		}
	}

	Swapchain::~Swapchain() {
		for (auto imageView : _imageViews) {
			vkDestroyImageView(_device.device(), imageView, nullptr);
		}
		vkDestroySwapchainKHR(_device.device(), _swapchain, nullptr);
	}
}