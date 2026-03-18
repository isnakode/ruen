#include "slider.hpp"

#include <algorithm>

void WSlider::draw(Renderer& engine) {
  // 1. Ambil acuan dari bounds utama (Widget Area)
  // Misal: bounds adalah {x, y, w, h}
  float actualBarH = 4.0f;
  float centerY = rect.y + (rect.h / 2.0f);
  float topBar = centerY - (actualBarH / 2.0f);

  // 2. Draw Background Bar
  // Kita buat Rect baru langsung di tempat (In-place)
  engine.drawRect({rect.x, topBar, rect.w, actualBarH}, 0xffeeeeee);

  // 3. Draw Progress Bar
  // Tinggal ganti lebarnya saja
  engine.drawRect({rect.x, topBar, rect.w * value, actualBarH}, 0xffab80f3);

  // 4. Draw Handle (Knob)
  // Center-nya adalah (x + progress, centerY)
  Offset knobCenter = {rect.x + (rect.w * value), centerY};

  // Radius tetap pakai setengah tinggi widget agar penuh
  engine.drawCircle({knobCenter, rect.h / 2.0f}, 0xff370c82);
}

WSlider::WSlider(WSliderOption option) {
  this->rect.setSize(option.size);
  this->color = option.color;
  this->value = option.value;
}

void WSlider::handle(const Event& event) {
  if (event.type == EventType::MouseDown ||
      event.type == EventType::MouseMove) {
    auto mouseEvt = static_cast<const MouseEvent*>(&event);
    float localX = mouseEvt->x - this->rect.x;
    value = (std::clamp)(localX / this->rect.w, 0.0f, 1.0f);

    isDirty = true;
    if (onChange) onChange(value);
  }
}

namespace ui {
unique_ptr<WSlider> slider(WSliderOption option) {
  return make_unique<WSlider>(option);
}
}
