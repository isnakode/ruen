#pragma once
#include "../BaseElement.hpp"

struct WProgressBarOption {
  Size size{150, 15};
  uint32_t color{0xff000000};
  float value{0.0};
};

struct WProgressBar : IElement {
  uint32_t color;
  float value;

  WProgressBar(WProgressBarOption option);

  void draw(Renderer& engine) override;
};

namespace ui {
unique_ptr<WProgressBar> progressBar(WProgressBarOption option);
}
