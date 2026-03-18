#include "ProgressBar.hpp"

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

unique_ptr<WProgressBar> ProgressBar(WProgressBarOption option) {
  return make_unique<WProgressBar>(option);
}
