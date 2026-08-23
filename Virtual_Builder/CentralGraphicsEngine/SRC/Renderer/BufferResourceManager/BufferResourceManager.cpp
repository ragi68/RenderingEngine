#include "BufferResourceManager.h"

namespace VBuild {

	uint32_t BufferResourceManager::createVertexBuffer(const std::vector<Vertex>& data)
	{
		_vertexBuffers.push_back(std::make_unique<Buffer<Vertex>>(_device));
		_vertexBuffers.back()->upload(data, _deviceAlloc);
		return static_cast<uint32_t>(_vertexBuffers.size() - 1);
	}
	uint32_t BufferResourceManager::createUniformBuffer()
	{
		VkDescriptorPool pool = _poolAlloc.allocateFromPool();
		_uniformBuffers.push_back(std::make_unique<Buffer<MVP>>(_device, pool, _poolAlloc.getUBOLayout(), _uboAlloc));
		return static_cast<uint32_t>(_uniformBuffers.size() -1);
	}
	uint32_t BufferResourceManager::createIndexBuffer(const std::vector<uint32_t>& data) {
		_indexBuffers.push_back(std::make_unique<Buffer<uint32_t>>(_device));
		_indexBuffers.back()->upload(data, _deviceAlloc);
		return static_cast<uint32_t>(_indexBuffers.size() - 1);
	}
	uint32_t BufferResourceManager::createMiscBuffer(uint32_t size, uint32_t count) {
		_idBuffers.resize(count);
		for (auto& b : _idBuffers) {
			b = std::make_unique<Buffer<INT_32>>(_device);
			b->createMiscBuffer(size);
		}
		return 0;
	}

	void BufferResourceManager::updateVertexBuffer(uint32_t id, const std::vector<Vertex>& data)
	{
		_vertexBuffers[id].get()->upload(data, _deviceAlloc);
	}
	void BufferResourceManager::updateUniformBuffer(uint32_t id, const MVP& data) {
		_uniformBuffers[id].get()->update(data);
	}
	void BufferResourceManager::updateIndexBuffer(uint32_t id, const std::vector<uint32_t>& data) {
		_indexBuffers[id].get()->upload(data, _deviceAlloc);
	}
	
}