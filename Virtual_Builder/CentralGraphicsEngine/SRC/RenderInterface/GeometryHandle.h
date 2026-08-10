#pragma once
#include "Renderer/RenderObjects/RenderObjects.h"
namespace VBuild{
	class Renderer;
	
	struct GeometryHandle {
	public:
		RenderObject obj;
	private:
		friend Renderer;
	};
}