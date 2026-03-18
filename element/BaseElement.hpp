#pragma once

#include "../core/event.hpp"
#include "../core/types.hpp"
#include "../renderer/renderer.hpp"

struct IElement {
  virtual ~IElement() = default;

  Rect rect{0, 0, 0, 0};

  bool isDirty = false;
  unsigned int flex = 0;

  virtual void handle(const Event& event) {}

  virtual Size measure(Size availableSize = Size::Auto()) { return {0, 0}; };
  virtual void draw(Renderer& engine) = 0;
  virtual void layout(Offset position, Size availableSize = Size::Auto()) {
    this->rect.x = position.x;
    this->rect.y = position.y;
  };

  virtual IElement* hitTest(Offset offset) {
    bool inX = offset.x >= rect.x && offset.x <= rect.right();
    bool inY = offset.y >= rect.y && offset.y <= rect.bottom();
    return inX && inY ? this : nullptr;
  }
};
