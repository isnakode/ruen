#include "checkbox.hpp"

#include "../../core/icons.hpp"

void WCheckbox::draw(Renderer& engine) {
  engine.drawRect(rect, color);
  if (isChecked) {
    engine.drawGeometry(
        IconRegistry::Get(IconID::Checkmark),
        rect.size(),
        rect.position()
    );
  }
}

void WCheckbox::handle(const Event& event) {
  if (event.type == EventType::MouseDown) {
    isChecked = !isChecked;
    isDirty = true;
    if (onChange) onChange(isChecked);
  }
}

WCheckbox::WCheckbox(WCheckboxOption option, bool value) {
  isChecked = value;
  onChange = option.onChange;
  rect.setSize({20, 20});
}

unique_ptr<WCheckbox> Checkbox(WCheckboxOption option, bool value) {
  return make_unique<WCheckbox>(option, value);
}
