#pragma once
#include <functional>

#include "../BaseElement.hpp"

struct WRadioOption {
  uint32_t color = 0xff232323;
  float size = 20;
  std::function<void(bool value)> onChange = nullptr;
};

struct WRadio : IElement {
  uint32_t color;
  bool isChecked = false;

  WRadio(WRadioOption option, bool value);

  void draw(Renderer& engine) override;
  void handle(const Event& event) override;

 private:
  std::function<void(bool value)> onChange;
};

unique_ptr<WRadio> Radio(WRadioOption option, bool value);
