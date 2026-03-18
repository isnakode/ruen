#include "radio.hpp"

void WRadio::draw(Renderer& engine) {
  Offset center = rect.center();
  float radius = rect.w / 2.0f;

  engine.drawOutlineCircle({center, radius}, color, 2.0f);
  if (isChecked) {
    float padding = rect.w * 0.2f;
    engine.drawCircle({center, radius - padding}, color);
  }
}

void WRadio::handle(const Event& event) {
  if (event.type == EventType::MouseDown) {
    isChecked = !isChecked;
    if (onChange) onChange(isChecked);
    isDirty = true;
  }
}

WRadio::WRadio(WRadioOption option, bool value) {
  rect.setSize(option.size);
  color = option.color;
}

namespace ui {
unique_ptr<WRadio> radio(WRadioOption option, bool value) {
  return make_unique<WRadio>(option, value);
}
}
