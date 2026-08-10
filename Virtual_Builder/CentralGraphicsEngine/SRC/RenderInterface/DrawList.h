#pragma once
#include "GeometryHandle.h"
#include <vector>
#include "glm/glm.hpp"

namespace VBuild {
	struct DrawCommand {
		GeometryHandle handle;
		glm::mat4 model;
		uint32_t uboID;
	};

	using drawList = std::vector<DrawCommand>;
}