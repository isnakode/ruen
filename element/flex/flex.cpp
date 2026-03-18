#include "flex.hpp"

WFlex::WFlex(unsigned int flex_value, unique_ptr<IElement> child) {
  this->IElement::flex = flex_value;
  this->IFlexible::flex = flex_value;
  this->child = std::move(child);
}

void WFlex::draw(Renderer& engine) {
  if (child) child->draw(engine);
}

void WFlex::layout(Offset position, Size availableSize) {
  IElement::layout(position);
  if (child) {
    child->layout(position, availableSize);
    this->rect.setSize(child->rect.size());
  }
}

IElement* WFlex::hitTest(Offset offset) {
  if (child) {
    if (auto hit = child->hitTest(offset)) return hit;
  }
  return IElement::hitTest(offset);
}

namespace ui {
unique_ptr<WFlex> flex(unsigned int flex_value, unique_ptr<IElement> child) {
  return make_unique<WFlex>(flex_value, std::move(child));
}
unique_ptr<WFlex> flex(unique_ptr<IElement> child) {
  return make_unique<WFlex>(1, std::move(child));
}
}
