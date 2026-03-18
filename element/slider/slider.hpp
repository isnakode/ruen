#pragma once
#include <functional>

#include "../BaseElement.hpp"

struct WSliderOption {
  Size size{150, 15};
  uint32_t color{0xff000000};
  float value{0.0};
  std::function<void(float value)> onChange = nullptr;
};

struct WSlider : IElement {
  uint32_t color;
  float value;

  WSlider(WSliderOption option);

  void draw(Renderer& engine) override;
  void handle(const Event& event) override;

 private:
  std::function<void(float value)> onChange;
};

unique_ptr<WSlider> Slider(WSliderOption option);
