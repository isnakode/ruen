#pragma once
#include "../BaseElement.hpp"

struct WPadding : IElement {
  float left, top, right, bottom;
  unique_ptr<IElement> child;

  WPadding(PaddingData padding, unique_ptr<IElement> child);

  void draw(Renderer& engine) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
};

namespace ui {
unique_ptr<WPadding> padding(PaddingData padding, unique_ptr<IElement> child);
}
