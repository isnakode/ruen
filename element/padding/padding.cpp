#include "padding.hpp"

void WPadding::draw(Renderer& engine) { child->draw(engine); }

void WPadding::layout(Offset position, Size availableSize) {
  rect.setPosition(position);

  Size childAvailableSize = availableSize;
  if (childAvailableSize.width != SIZE_AUTO) {
    childAvailableSize.width -= (left + right);
    if (childAvailableSize.width < 0) childAvailableSize.width = 0;
  }
  if (childAvailableSize.height != SIZE_AUTO) {
    childAvailableSize.height -= (top + bottom);
    if (childAvailableSize.height < 0) childAvailableSize.height = 0;
  }

  child->layout({position.x + left, position.y + top}, childAvailableSize);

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

namespace ui {
unique_ptr<WPadding> padding(PaddingData padding, unique_ptr<IElement> child) {
  return make_unique<WPadding>(padding, std::move(child));
}
}
