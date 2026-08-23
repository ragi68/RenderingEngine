#pragma once

#include "Renderer/Main/Device/Device.h"
#include "VertexBuffer/vertexbuffer.h"
#include "UniformBuffer/UniformBuffers.h"
#include "MemoryAllocation/DescriptorPoolAllocator.h"
#include <vector>
#include <memory>
#define DescriptorSetLayout VkDescriptorSetLayout

namespace VBuild {
	class BufferResourceManager {
	public:
		BufferResourceManager(Device& device) : 
			_device(device), 
			_deviceAlloc(_device), 
			_uboAlloc(_device), 
			_poolAlloc(_device) {}
		~BufferResourceManager() {}

		uint32_t createVertexBuffer(const std::vector<Vertex>& data);
		uint32_t createUniformBuffer();
		uint32_t createIndexBuffer(const std::vector<uint32_t>& data);
		uint32_t createMiscBuffer(uint32_t size, uint32_t count);
		


		inline Buffer<Vertex>& getVertexBuffer(uint32_t id) const {
			return *_vertexBuffers[id];
		};
		inline Buffer<MVP>& getUniformBuffer(uint32_t id) const {
			return *_uniformBuffers[id];
		};
		inline Buffer<uint32_t>& getIndexBuffer(uint32_t id) const {
			return  *_indexBuffers[id];
		}
		inline Buffer<INT_32>& getMiscBuffer(uint32_t id) const {
			return *_idBuffers[id];
		}

		void updateVertexBuffer(uint32_t id, const std::vector<Vertex>& data);
		void updateUniformBuffer(uint32_t id, const MVP& data);
		void updateIndexBuffer(uint32_t id, const std::vector<uint32_t>& data);
		
		DescriptorPoolAllocator& getDescPoolAllocator() { return _poolAlloc; }
		
	private:
		Device& _device;

		std::vector<std::unique_ptr<Buffer<Vertex>>> _vertexBuffers;
		std::vector<std::unique_ptr<Buffer<MVP>>> _uniformBuffers;
		std::vector<std::unique_ptr<Buffer<uint32_t>>> _indexBuffers;

		std::vector<std::unique_ptr<Buffer<INT_32>>> _idBuffers;

		MemAlloc<MemTypes::DEVICE> _deviceAlloc;
		MemAlloc<MemTypes::UBO> _uboAlloc;

		DescriptorPoolAllocator _poolAlloc;
		

	};
}


