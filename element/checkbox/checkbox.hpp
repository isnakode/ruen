#pragma once
#include "../BaseElement.hpp"

struct WCheckboxOption {
  uint32_t color = 0xfff3c584;
  std::function<void(bool value)> onChange = nullptr;
};

struct WCheckbox : IElement {
  uint32_t color;
  bool isChecked = false;

  WCheckbox(WCheckboxOption option, bool value);

  void draw(Renderer& engine) override;
  void handle(const Event& event) override;
  // void layout(Offset position, Size availableSize = Size::Auto()) override;

 private:
  std::function<void(bool value)> onChange;
};

namespace ui {
unique_ptr<WCheckbox> checkbox(WCheckboxOption option, bool value);
}
