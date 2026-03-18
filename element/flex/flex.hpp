#pragma once
#include "../BaseElement.hpp"
#include "../IFlexible.hpp"

struct WFlex : IElement, IFlexible {
  unique_ptr<IElement> child;

  WFlex(unsigned int flex_value, unique_ptr<IElement> child);

  void draw(Renderer& engine) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
  IElement* hitTest(Offset offset) override;
};

namespace ui {
unique_ptr<WFlex> flex(unsigned int flex_value, unique_ptr<IElement> child = nullptr);
unique_ptr<WFlex> flex(unique_ptr<IElement> child = nullptr);
}
