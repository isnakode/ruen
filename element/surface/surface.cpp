#include "surface.hpp"

void WSurface::draw(Renderer& engine) {
  engine.drawRect(rect, color);
  if (child) child->draw(engine);
}

void WSurface::layout(Offset position, Size availableSize) {
  IElement::layout(position);

  // Surface should use availableSize if it doesn't have a fixed size
  if (this->rect.w == SIZE_AUTO && availableSize.width != SIZE_AUTO) {
    this->rect.w = availableSize.width;
  }
  if (this->rect.h == SIZE_AUTO && availableSize.height != SIZE_AUTO) {
    this->rect.h = availableSize.height;
  }

  if (child) {
    child->layout(position, {this->rect.w, this->rect.h});
    // If surface had auto size and child computed a size, use child's size
    if (this->rect.w == SIZE_AUTO) this->rect.w = child->rect.w;
    if (this->rect.h == SIZE_AUTO) this->rect.h = child->rect.h;
  }
}

WSurface::WSurface(WSurfaceOption option, unique_ptr<IElement> child) {
  this->rect.setSize({option.width, option.height});
  this->color = option.color;
  this->child = std::move(child);
}

namespace ui {
unique_ptr<WSurface> surface(WSurfaceOption option, unique_ptr<IElement> child) {
  return make_unique<WSurface>(option, std::move(child));
}
unique_ptr<WSurface> surface(unique_ptr<IElement> child) {
  return make_unique<WSurface>(WSurfaceOption{}, std::move(child));
}
}
