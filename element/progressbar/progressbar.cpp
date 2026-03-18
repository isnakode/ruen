#include "progressbar.hpp"

void WProgressBar::draw(Renderer& engine) {
  engine.drawRect(rect, 0xffeeeeee);
  Rect progressRect = this->rect;
  progressRect.w *= value;
  engine.drawRect(progressRect, color);
}

WProgressBar::WProgressBar(WProgressBarOption option) {
  this->rect.setSize(option.size);
  this->color = option.color;
  this->value = option.value;
}

namespace ui {
unique_ptr<WProgressBar> progressBar(WProgressBarOption option) {
  return make_unique<WProgressBar>(option);
}
}
