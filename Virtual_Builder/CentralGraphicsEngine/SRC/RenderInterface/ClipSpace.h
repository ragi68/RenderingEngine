#pragma once
//recieve pixel coordinates of the coordinates inputted per shape and store them 
//per render input check if the mouse hovers over the object thru simple coordinate checks
// if it is then "selected" print to terminal otherwise no
// multithread the selection process if we need to loop thru all objects? but easier to just do checks at the moment of rendering


#include "Camera/Camera.h"
namespace VBuild {

	struct objClipSpace {
		double x;
		double y;
		uint32_t uboID;
	};

	using objClipList = std::vector<objClipSpace>;
}