#include "EventSystem.h"

namespace VBuild {
	std::unordered_map<events, std::vector<Listener*>> EventSystem::_eventMapping;
	std::vector<std::unique_ptr<Listener>> EventSystem::listenerStack;
}