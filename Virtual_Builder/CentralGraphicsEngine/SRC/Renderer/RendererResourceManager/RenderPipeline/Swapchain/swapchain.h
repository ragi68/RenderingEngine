#pragma once
#define NOMINMAX
#include <vector>
#include <vulkan/vulkan.h>
#include "Renderer/Main/Device/Device.h"
#include "Renderer/Main/Surface/SurfaceKHR.h"

namespace VBuild {
	class Swapchain {
	public:
		Swapchain() = default;
		Swapchain(Device& devices, SurfaceKHR& surface, void* win);

		void createImageViews();
		void createSwapchain(Device& devices, SurfaceKHR& surface, void* win);
		void destroyImageViews();

		inline VkSwapchainKHR getSwapchain() const {return _swapchain;}
		inline VkSurfaceFormatKHR getFormat() const { return _surfaceFormat; }
		inline VkExtent2D getExtent() const { return _extent; }
		inline const std::vector<VkImageView>& getImageViews() const { return _imageViews; }


		inline VkResult acquireNextImage(VkSemaphore semaphore, uint32_t& imageIndex) {
			VkResult res = 
				vkAcquireNextImageKHR(_device.device(), _swapchain, UINT64_MAX, semaphore, VK_NULL_HANDLE, &imageIndex);
			return res;
		}

		~Swapchain();

		Swapchain(const Swapchain&) = delete;
		Swapchain& operator=(const Swapchain&) = delete;

	private:
		VkExtent2D chooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities, void* win);
		VkSurfaceFormatKHR chooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR> formats);
		VkPresentModeKHR chooseSurfacePresentMode(const std::vector<VkPresentModeKHR> presentModes);

	private:
		VkSwapchainKHR _swapchain = VK_NULL_HANDLE;
		VkSwapchainKHR _oldSwapchain = VK_NULL_HANDLE;
		VkExtent2D _extent;
		VkSurfaceFormatKHR _surfaceFormat;
		VkPresentModeKHR _presentMode;

		Device& _device;
		SurfaceKHR& _surface;

		struct SwapChainDetails {
			VkSurfaceCapabilitiesKHR _capabilities;
			std::vector<VkSurfaceFormatKHR> _formats;
			std::vector<VkPresentModeKHR> _presentModes;
		};

		std::vector<VkImage> _swapchainImages;
		std::vector<VkImageView> _imageViews;

	};
}