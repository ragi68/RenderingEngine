#pragma once
#include <vector>
#include <vulkan/vulkan.h>
#include "glm/glm.hpp"

namespace VBuild {
	struct Vertex {
		glm::vec3 pos;
		glm::vec3 color;

		static VkVertexInputBindingDescription bindingDescription() {
			VkVertexInputBindingDescription bD{};
			bD.binding = 0;
			bD.stride = sizeof(Vertex);
			bD.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
			return bD;
		}

		static std::vector<VkVertexInputAttributeDescription> attributeDescription() {
			std::vector<VkVertexInputAttributeDescription> attributes(2);

			attributes[0].binding = 0;
			attributes[0].format = VK_FORMAT_R32G32B32_SFLOAT;
			attributes[0].location = 0;
			attributes[0].offset = offsetof(Vertex, pos);

			attributes[1].binding = 0;
			attributes[1].format = VK_FORMAT_R32G32B32_SFLOAT;
			attributes[1].location = 1;
			attributes[1].offset = offsetof(Vertex, color);

			return attributes;

		}
	};
}