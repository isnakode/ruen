#include "button.hpp"

void WButton::draw(Renderer& engine) {
  engine.drawRect(rect, color);
  if (child) child->draw(engine);
}

void WButton::layout(Offset position, Size availableSize) {
  IElement::layout(position);

  rect.w = option.width;
  rect.h = option.height;

  if (rect.w < 0 && availableSize.width >= 0) rect.w = availableSize.width;
  if (rect.h < 0 && availableSize.height >= 0) rect.h = availableSize.height;

  if (child) {
    child->layout(position, {rect.w, rect.h});
    if (option.width < 0) rect.w = child->rect.w;
    if (option.height < 0) rect.h = child->rect.h;
  }
}
void WButton::handle(const Event& event) {
  if (event.type == EventType::MouseDown && onClick) {
    onClick();
  }
}

WButton::WButton(WButtonOption option, unique_ptr<IElement> child) : option(option) {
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
