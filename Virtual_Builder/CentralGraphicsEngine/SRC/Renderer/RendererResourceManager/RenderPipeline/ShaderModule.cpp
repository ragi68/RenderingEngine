#include "ShaderModule.h"
namespace VBuild {
	ShaderModule::ShaderModule(VkDevice device, const char* path) : _device(device) {
		auto shader = ReadFile::readFile(path);

		VkShaderModuleCreateInfo shaderModuleInfo{};
		shaderModuleInfo.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
		shaderModuleInfo.pCode = reinterpret_cast<const uint32_t*>(shader.data());
		shaderModuleInfo.codeSize = shader.size();

		if (vkCreateShaderModule(_device, &shaderModuleInfo, nullptr, &_shaderModule) != VK_SUCCESS)
			throw std::runtime_error("can't make shader");
	}

	void ShaderModule::destroyModule() {
		vkDestroyShaderModule(_device, _shaderModule, nullptr);
	}
}