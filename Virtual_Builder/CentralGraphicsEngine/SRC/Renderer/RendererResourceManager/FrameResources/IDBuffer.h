#pragma once
#include "vulkan/vulkan.h"
#include "Renderer/Main/Device/Device.h"

namespace VBuild {
	class IDBuffer {
	public:
		IDBuffer() = default;
		IDBuffer(Device& device, const VkExtent2D& extent) : d(device) {
			create(extent);
		}

		void recreateIDBuffer(const VkExtent2D& extent) {
			destroy();
			create(extent);
		}

		inline VkImageView getView() const { return IDImageView; }

		inline const VkImage getImage() const { return IDImage; }


		~IDBuffer() {
			destroy();
		}

	private:
		void create(const VkExtent2D& extent) {
			VkExtent3D ext;
			ext.height = extent.height;
			ext.width = extent.width;
			ext.depth = 1;

			VkImageCreateInfo imgInfo{};
			imgInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
			imgInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
			imgInfo.format = VK_FORMAT_R32_UINT;
			imgInfo.extent = ext;
			imgInfo.arrayLayers = 1;
			imgInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
			imgInfo.mipLevels = 1;
			imgInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
			imgInfo.usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
			imgInfo.samples = VK_SAMPLE_COUNT_1_BIT;
			imgInfo.imageType = VK_IMAGE_TYPE_2D;
			vkCreateImage(d.device(), &imgInfo, nullptr, &IDImage);

			VkMemoryRequirements memReqs;
			vkGetImageMemoryRequirements(d.device(), IDImage, &memReqs);

			VkMemoryAllocateInfo memInfo{};
			memInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
			memInfo.allocationSize = memReqs.size;
			memInfo.memoryTypeIndex = d.findMemoryType(memReqs.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

			vkAllocateMemory(d.device(), &memInfo, nullptr, &IDMem);
			vkBindImageMemory(d.device(), IDImage, IDMem, 0);

			VkImageViewCreateInfo imgViewInfo{};
			imgViewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
			imgViewInfo.image = IDImage;
			imgViewInfo.format = VK_FORMAT_R32_UINT;
			imgViewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
			imgViewInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
			imgViewInfo.subresourceRange.levelCount = 1;
			imgViewInfo.subresourceRange.layerCount = 1;
			vkCreateImageView(d.device(), &imgViewInfo, nullptr, &IDImageView);
		}

		

		void destroy() {
			vkDestroyImageView(d.device(), IDImageView, nullptr);
			vkDestroyImage(d.device(), IDImage, nullptr);
			vkFreeMemory(d.device(), IDMem, nullptr);
		}


		Device& d;
		VkImage IDImage;
		VkDeviceMemory IDMem;
		VkImageView IDImageView;
	};
}