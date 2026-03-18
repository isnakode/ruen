#include "padding.hpp"

void WPadding::draw(Renderer& engine) { child->draw(engine); }

void WPadding::layout(Offset position) {
  rect.setPosition(position);
  child->layout({position.x + left, position.y + top});

  rect.w = child->rect.w + (left + right);
  rect.h = child->rect.h + (top + bottom);
}

WPadding::WPadding(PaddingData padding, unique_ptr<IElement> child) {
  left = padding.left;
  right = padding.right;
  top = padding.top;
  bottom = padding.bottom;
  this->child = std::move(child);
}

unique_ptr<WPadding> Padding(PaddingData padding, unique_ptr<IElement> child) {
  return make_unique<WPadding>(padding, std::move(child));
}
