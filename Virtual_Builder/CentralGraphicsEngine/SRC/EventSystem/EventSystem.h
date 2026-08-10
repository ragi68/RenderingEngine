#pragma once  
#include "Listener.h"  
#include "Event.h"  
#include <queue>  
#include "IncludeHeaders.h"


namespace VBuild {  
#define ASSERT(x) std::cout << x;  
	class EventSystem {  
		friend class Listener;  
	public:  
		EventSystem() { ASSERT("Singleton event system made.\n") }  
		~EventSystem() {}  

		EventSystem(const EventSystem&) = delete;  
		EventSystem& operator=(const EventSystem&) = delete;  

		static EventSystem& getInstance() {   
			static EventSystem instance;  
			return instance;  
		}  

		inline void addEventToQueue(std::unique_ptr<Event> e) { 
			_eventQueue.push(std::move(e)); 
		}  

		void registerListener(std::unique_ptr<Listener> listener) {
			for (events e : listener->getEvents()) {
				_eventMapping[e].push_back(listener.get());
			}

			listenerStack.push_back(std::move(listener));  
		}  

		void deleteRegisteredListener(Listener* listener) {  
			for (auto& [type, vec] : _eventMapping) {  
				vec.erase(std::remove(vec.begin(), vec.end(), listener), vec.end());  
			}  
			auto it = std::remove_if(listenerStack.begin(), listenerStack.end(),  
				[listener](const std::unique_ptr<Listener>& ptr) {  
					return ptr.get() == listener;  
				}  
			);  
			listenerStack.erase(it, listenerStack.end());  
		}  

		void dispatch() {  
			while (!_eventQueue.empty()) {  
				Event* e = _eventQueue.front().get();  
				auto& listeners = _eventMapping[e->GetEventType()];  
				for (Listener* i : listeners) {  
					e->_handled = i->onEvent(*e);

					//if (e->_handled) break;
				} 
				_eventQueue.pop();
			}  
		}

		inline const std::vector<std::unique_ptr<Listener>>& getStack() const {
			return listenerStack;
		}

	protected:  
		std::queue<std::unique_ptr<Event>> _eventQueue;  
		static std::unordered_map<events, std::vector<Listener*>> _eventMapping;  
		static std::vector<std::unique_ptr<Listener>> listenerStack;  

	};  
}
