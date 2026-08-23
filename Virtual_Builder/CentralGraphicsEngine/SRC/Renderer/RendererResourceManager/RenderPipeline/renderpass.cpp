#include "renderpass.h"


namespace VBuild {
	Renderpass::Renderpass(Device& device, Swapchain& swapchain) : _device(device) {

		//color attachment for renderpass
		VkAttachmentDescription colorAttachment{};
		colorAttachment.format = swapchain.getFormat().format;
		colorAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
		colorAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
		colorAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
		colorAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		colorAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
		colorAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
		colorAttachment.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

		VkAttachmentReference colorAttachmentRef{};
		colorAttachmentRef.attachment = 0;
		colorAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

		
		VkSubpassDependency dependencyInfo{};
		dependencyInfo.srcSubpass = VK_SUBPASS_EXTERNAL;
		dependencyInfo.dstSubpass = 0;
		dependencyInfo.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
		dependencyInfo.srcAccessMask = 0;
		dependencyInfo.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
		dependencyInfo.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;

		//depth attachment
		VkAttachmentDescription depthAttachment{};
		depthAttachment.format = VK_FORMAT_D32_SFLOAT;
		depthAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
		depthAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
		depthAttachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
		depthAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		depthAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
		depthAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
		depthAttachment.finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

		VkAttachmentReference depthAttachmentRef{};
		depthAttachmentRef.attachment = 1;
		depthAttachmentRef.layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;

		//ID attachment
		VkAttachmentDescription idAttachment{};
		idAttachment.format = VK_FORMAT_R32_UINT;
		idAttachment.samples = VK_SAMPLE_COUNT_1_BIT;
		idAttachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
		idAttachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
		idAttachment.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
		idAttachment.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
		idAttachment.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
		idAttachment.finalLayout = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;

		VkAttachmentReference idAttachmentRef{};
		idAttachmentRef.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
		idAttachmentRef.attachment = 2;

		//Subpass dependency to make sure that the pipeline correctly transitions from color write to transfer src write
		VkSubpassDependency idDep{};
		idDep.srcSubpass = 0;
		idDep.dstSubpass = VK_SUBPASS_EXTERNAL;
		idDep.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
		idDep.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
		idDep.dstStageMask = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
		idDep.dstStageMask = VK_PIPELINE_STAGE_TRANSFER_BIT;
		idDep.dstAccessMask = VK_ACCESS_TRANSFER_READ_BIT;

		const VkAttachmentReference refs[] = { colorAttachmentRef, idAttachmentRef };

		VkSubpassDescription subpass{};
		subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
		subpass.colorAttachmentCount = 2;
		subpass.pColorAttachments = refs;
		subpass.pDepthStencilAttachment = &depthAttachmentRef;

		const VkAttachmentDescription attachments[] = { colorAttachment, depthAttachment, idAttachment };
		const VkSubpassDependency dependencies[] = { dependencyInfo, idDep };
		VkRenderPassCreateInfo renderPassInfo{};
		renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
		renderPassInfo.attachmentCount = 3;
		renderPassInfo.pAttachments = attachments;
		renderPassInfo.subpassCount = 1;
		renderPassInfo.pSubpasses = &subpass;
		renderPassInfo.dependencyCount = 2;
		renderPassInfo.pDependencies = dependencies;

		if (vkCreateRenderPass(_device.device(), &renderPassInfo, nullptr, &_renderpass) != VK_SUCCESS)
			throw std::runtime_error("failed to create render pass!");

		if (_renderpass == VK_NULL_HANDLE) {
			throw std::runtime_error("render pass is null after creation!");
		}

	}

	Renderpass::~Renderpass() {
		vkDestroyRenderPass(_device.device(), _renderpass, nullptr);
	}
}