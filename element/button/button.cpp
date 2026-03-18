#include "button.hpp"

void WButton::draw(Renderer& engine) {
  engine.drawRect(rect, color);
  if (child) child->draw(engine);
}

void WButton::layout(Offset position, Size availableSize) {
  IElement::layout(position);
  if (child) {
    child->layout(position, availableSize);
    rect.setSize(child->rect.size());
  }
}
void WButton::handle(const Event& event) {
  if (event.type == EventType::MouseDown && onClick) {
    onClick();
  }
}

WButton::WButton(WButtonOption option, unique_ptr<IElement> child) {
  this->rect.setSize({option.width, option.height});
  this->color = option.color;
  this->onClick = option.onClick;
  this->child = std::move(child);
}

namespace ui {
unique_ptr<WButton> button(WButtonOption option, unique_ptr<IElement> child) {
  return make_unique<WButton>(option, std::move(child));
}
}
