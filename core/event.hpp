#pragma once
enum class EventCategory { None = 0, Mouse, Keyboard, Window, Focus };

enum class EventType {
  None,

  // mouse
  MouseMove,
  MouseDown,
  MouseUp,
  MouseEnter,
  MouseLeave,
  MouseScroll,

  // keyboard
  KeyDown,
  KeyUp,
  CharInput,

  // window
  WindowResize,
  WindowClose,

  // focus
  FocusGained,
  FocusLost
};

struct Event {
  EventType type;
  EventCategory category;

  bool handled = false;
};

enum class MouseButton { LEFT, MIDDLE, RIGHT, X1, X2 };

struct MouseEvent : Event {
  float x;
  float y;
  MouseButton button;

  MouseEvent(float x, float y, MouseButton button)
      : x(x), y(y), button(button) {
    category = EventCategory::Mouse;
  }
};

struct KeyEvent : Event {
  int key;
  bool repeat;

  KeyEvent(int key, bool repeat) : key(key), repeat(repeat) {
    category = EventCategory::Keyboard;
  }
};

struct CharEvent : Event {
  wchar_t character;

  CharEvent(wchar_t character) : character(character) {
    type = EventType::CharInput;
    category = EventCategory::Keyboard;
  }
};
