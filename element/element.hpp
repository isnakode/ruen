#pragma once
#include "BaseElement.hpp"

class Element : public IElement {
  unique_ptr<IElement> child;

 public:
  virtual unique_ptr<IElement> compose() = 0;

  void draw(Renderer& engine) override { child->draw(engine); }

  void layout(Offset position, Size availableSize = Size::Auto()) override {
    IElement::layout(position);

    if (!child) child = compose();

    child->layout(position, availableSize);
    this->rect.setSize(child->rect.size());
  }
};
