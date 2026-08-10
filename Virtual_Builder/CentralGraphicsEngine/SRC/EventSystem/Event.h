#pragma once
#include <queue>
#include <functional>
#include <memory>

/*
Build a listner-observer model to add event from Window.Cpp to Application.h event-queue
*/


namespace VBuild {

#define KEY_PARAMS int keycode, int scancode, int action, int mods
#define MOUSE_BUTTON_PARAMS int button, int action, int mods
#define CHAR_PARAMS unsigned int codepoint

	enum events {
		WINDOW_RESIZE = 1 << 0,
		WINDOW_CLOSE = 1 << 2,
		KEY_PRESS = 1 << 3,
		KEY_RELEASE = 1 << 4,
		KEY_HOLD = 1 << 5,
		MOUSE_MOVE = 1 << 6,
		MOUSE_PRESS = 1 << 7,
		MOUSE_SCROLL = 1 << 8,
		HAND_GRAB = 1 << 9,				//GRAB and MOVE are for the Comp. Vis. add-on events added in now for better future implementation
		HAND_MOVE = 1 << 10,
		NONE
	};

	enum eventCategories {
		APP = 1 << 0,
		INPUT = 1 << 1,
		KEY = 1 << 2,
		MOUSE = 1 << 3,
		RENDERER = 1 << 4,
		PHYSICS	 = 1 << 5

	};

#define EVENT(e) \
	virtual events GetEventType() const override { return events::e; } \
	virtual const char* GetName() const override { return #e; } \

#define EVENT_CAT(c) virtual int getFlags() const override{return static_cast<int>(c);}

	class Event {
	public:
		Event() {}
		Event(const Event&) = delete;
		Event& operator=(const Event&) = delete;

		virtual ~Event() = default;

		virtual events GetEventType() const = 0;
		virtual const char* GetName() const = 0;

		virtual int getFlags() const = 0;

		bool _handled = false;
	};

}

