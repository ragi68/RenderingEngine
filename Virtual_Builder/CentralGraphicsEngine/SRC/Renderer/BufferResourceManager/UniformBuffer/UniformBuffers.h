#pragma once

#include "glm/glm.hpp"

namespace VBuild {
	struct MVP {
		glm::mat4 model;
		glm::mat4 view;
		glm::mat4 proj;
	};
}