#include "placeholder.hpp"

WPlaceholder::WPlaceholder(WPlaceholderOption option) : option(option) {
  rect.setSize({option.width, option.height});
}

void WPlaceholder::draw(Renderer& engine) {
  // Draw semi-transparent background
  engine.drawRect(rect, option.color);

  // Draw an 'X' to indicate it's a placeholder
  vector<Point> line1 = { {rect.x, rect.y}, {rect.right(), rect.bottom()} };
  engine.drawPolyLine(line1, false);

  vector<Point> line2 = { {rect.x, rect.bottom()}, {rect.right(), rect.y} };
  engine.drawPolyLine(line2, false);

  // Draw outline box (simulate using polyline)
  vector<Point> box = {
    {rect.x, rect.y},
    {rect.right(), rect.y},
    {rect.right(), rect.bottom()},
    {rect.x, rect.bottom()}
  };
  engine.drawPolyLine(box, true);
}

void WPlaceholder::layout(Offset position, Size availableSize) {
  IElement::layout(position);

  if (option.width < 0 && availableSize.width >= 0) {
    rect.w = availableSize.width;
  }
  if (option.height < 0 && availableSize.height >= 0) {
    rect.h = availableSize.height;
  }
}

namespace ui {
unique_ptr<WPlaceholder> placeholder(WPlaceholderOption option) {
  return make_unique<WPlaceholder>(option);
}
}
