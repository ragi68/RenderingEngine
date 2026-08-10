#pragma once
#include "Renderer/Renderer.h"
#include "RenderInterface/GeometryHandle.h"
#include <algorithm>
namespace VBuild {

	class SceneManager {		
	public:
		struct Object;
		SceneManager(Renderer& renderer) : _renderer(renderer) {}
		~SceneManager() {}
		void update(const CameraData& data) {
			std::sort(_objectList.begin(), _objectList.end(), [](const Object& a, const Object& b) {
				return a.handle.obj.vertexID < b.handle.obj.vertexID;
				}
			);

			drawList list;
			for (const auto& obj : _objectList) {
				DrawCommand cmd;
				cmd.handle = obj.handle;
				cmd.model = obj.transform;
				cmd.uboID = obj.uboID;
				list.push_back(cmd);
			}

			_renderer.submitDrawCommands(list, data);
		}

		GeometryHandle registerGeometry(const std::vector<Vertex>& vertecies, const std::vector<uint32_t>& indices) {
			return _renderer.registerGeometry(vertecies, indices);
		}

		uint32_t addObject(GeometryHandle handle, glm::mat4 transform) {
			Object obj{};
			obj.handle = handle;
			obj.transform = transform;
			obj.uboID = _renderer.getBufResourceManager()->createUniformBuffer();
			_objectList.push_back(obj);

			return _objectList.size() - 1;
		}
		
	private:
		Renderer& _renderer;
		struct Object {
			GeometryHandle handle;
			uint32_t uboID;
			glm::mat4 transform;
		};

		std::vector<Object> _objectList;

		

	};
}