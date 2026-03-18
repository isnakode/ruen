#pragma once
#include "../../core/icons.hpp"
#include "../BaseElement.hpp"

struct WIcon : IElement {
  IconID id;

  WIcon(IconID id);

  void draw(Renderer& engine) override;
};

namespace ui {
unique_ptr<WIcon> icon(IconID id);
}
