#pragma once
#include "Event.h"
#include <vector>
namespace VBuild {

	class Listener {
		friend class EventSystem;
	public:
		Listener() {}
		~Listener() {}

		virtual const char* getName() const = 0;
		virtual uint32_t getCategory() const = 0;
		virtual const std::vector<events>& getEvents() const = 0;
		virtual bool onEvent(const Event& e) = 0;
		virtual bool onUpdate() = 0;
	};
}