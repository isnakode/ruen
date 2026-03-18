#pragma once
#include "../BaseElement.hpp"

struct WPadding : IElement {
  float left, top, right, bottom;
  unique_ptr<IElement> child;

  WPadding(PaddingData padding, unique_ptr<IElement> child);

  void draw(Renderer& engine) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
};

unique_ptr<WPadding> Padding(PaddingData padding, unique_ptr<IElement> child);
