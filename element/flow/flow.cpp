#include "flow.hpp"

void WFlow::draw(Renderer& engine) {
  for (auto& c : children) {
    c->draw(engine);
  }
}

IElement* WFlow::hitTest(Offset offset) {
  for (auto& c : children) {
    if (auto hit = c->hitTest(offset)) return hit;
  }
  return nullptr;
}

void WFlow::layout(Offset pos) {
  IElement::layout(pos);
  this->rect.setSize({0, 0});

  Offset currentChildPos = pos;

  for (auto& c : children) {
    c->layout(currentChildPos);

    if (direction == FlowDirection::Col) {
      float childH = c->rect.h;
      float childW = c->rect.w;

      currentChildPos.y += childH;

      this->rect.h += childH;
      this->rect.w = (std::max)(this->rect.w, childW);
    } else {
      float childH = c->rect.h;
      float childW = c->rect.w;

      currentChildPos.x += childW;

      this->rect.w += childW;
      this->rect.h = (std::max)(this->rect.h, childH);
    }
  }
}
