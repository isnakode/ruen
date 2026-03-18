#include "surface.hpp"

void WSurface::draw(Renderer& engine) {
  engine.drawRect(rect, color);
  if (child) child->draw(engine);
}

void WSurface::layout(Offset position) {
  IElement::layout(position);
  if (child) {
    child->layout(position);
    this->rect.setSize(child->rect.size());
  }
}
WSurface::WSurface(WSurfaceOption option, unique_ptr<IElement> child) {
  this->rect.setSize({option.width, option.height});
  this->color = option.color;
  this->child = std::move(child);
}

namespace  ui {
unique_ptr<WSurface>
surface(WSurfaceOption option, unique_ptr<IElement> child) {
  return make_unique<WSurface>(option, std::move(child));
}
unique_ptr<WSurface> surface(unique_ptr<IElement> child) {
  return make_unique<WSurface>(WSurfaceOption{}, std::move(child));
}
}