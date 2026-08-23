#pragma once
#include "Event.h"

namespace VBuild {
	class KeyPressEvent : public Event {
	public:
		KeyPressEvent(int keycode, int mods) : keycode(keycode), mods(mods) {}
		EVENT(KEY_PRESS);
		EVENT_CAT((KEY | INPUT));

	private:
		uint32_t keycode;
		uint32_t mods;
	};

	class KeyReleaseEvent : public Event {
	public:
		KeyReleaseEvent(int keycode) : keycode(keycode) {}
		EVENT(KEY_RELEASE);
		EVENT_CAT((KEY | INPUT));
		
	private:
		uint32_t keycode;
	};

	class KeyHoldEvent : public Event {
	public:
		KeyHoldEvent(int keycode) : keycode(keycode) {}
		EVENT(KEY_HOLD);
		EVENT_CAT((KEY | INPUT));

	private:
		uint32_t keycode;
	};


	class MousePressEvent : public Event {
	public:
		MousePressEvent(int button) : button(button) {}
		EVENT(MOUSE_PRESS);
		EVENT_CAT((MOUSE | INPUT));

		inline uint32_t getButton() const { return button; }

	private:
		uint32_t button;
	};

	class MouseMoveEvent : public Event {
	public:
		MouseMoveEvent(double x, double y) : x(x), y(y) {}
		EVENT(MOUSE_MOVE);
		EVENT_CAT((MOUSE | INPUT));

		inline std::pair<double, double> getPos() const { return std::pair<double, double>(x, y); }
	private:
		double x, y;
	};

	class MouseScrollEvent : public Event {
	public:
		MouseScrollEvent(double y) : y(y) {}
		EVENT(MOUSE_SCROLL);
		EVENT_CAT((MOUSE | INPUT));

		inline double getYOffset() const { return y; }
	private:
		double y;
	};

	class WindowResizeEvent : public Event {
	public:
		WindowResizeEvent(float x, float y) : x(x), y(y) {}
		EVENT(WINDOW_RESIZE);
		EVENT_CAT(INPUT);

		inline std::pair<float, float> getSize() const { return std::pair<float, float>(x, y); }
	private:
		float x, y;
	};
}