#pragma once
#include "../BaseElement.hpp"

struct WSurfaceOption {
  float width = SIZE_AUTO;
  float height = SIZE_AUTO;
  uint32_t color = 0x00FFFFFF;
};

struct WSurface : IElement {
  WSurfaceOption option;
  uint32_t color;
  unique_ptr<IElement> child;

  WSurface(WSurfaceOption option, unique_ptr<IElement> child);

  Size measure(Size size) override { return {0, 0}; };
  void draw(Renderer& engine) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
};

namespace  ui
{
unique_ptr<WSurface>
surface(WSurfaceOption option, unique_ptr<IElement> child = nullptr);
unique_ptr<WSurface> surface(unique_ptr<IElement> child = nullptr);
  
}
