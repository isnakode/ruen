#pragma once
#include "../BaseElement.hpp"

struct WPlaceholderOption {
  float width = SIZE_AUTO;
  float height = SIZE_AUTO;
  uint32_t color = 0x33000000;
  uint32_t strokeColor = 0xff000000;
};

struct WPlaceholder : IElement {
  WPlaceholderOption option;

  WPlaceholder(WPlaceholderOption option);

  void draw(Renderer& engine) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
};

namespace ui {
unique_ptr<WPlaceholder> placeholder(WPlaceholderOption option = WPlaceholderOption{});
}
