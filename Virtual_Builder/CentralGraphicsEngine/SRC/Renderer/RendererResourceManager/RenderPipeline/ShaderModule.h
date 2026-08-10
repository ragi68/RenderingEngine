#pragma once
#include <vulkan/vulkan.h>
#include "General/readFile.h"
namespace VBuild {
	class ShaderModule {
	public:
		ShaderModule(VkDevice device, const char* path);
		inline VkShaderModule getShader() const { return _shaderModule; }
		void destroyModule();
		~ShaderModule() = default;
	private:
		VkShaderModule _shaderModule = VK_NULL_HANDLE;
		VkDevice _device = VK_NULL_HANDLE;
	};
}