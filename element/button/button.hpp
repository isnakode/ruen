#pragma once

#include <cstdint>
#include <functional>
#include <memory>

#include "../../core/event.hpp"
#include "../../core/types.hpp"
#include "../../renderer/renderer.hpp"
#include "../BaseElement.hpp"

struct WButtonOption {
  float width = SIZE_AUTO;
  float height = SIZE_AUTO;
  uint32_t color = 0xfff3c584;
  std::function<void()> onClick = nullptr;
};

struct WButton : IElement {
  WButtonOption option;
  uint32_t color;
  unique_ptr<IElement> child;

  WButton(WButtonOption option, unique_ptr<IElement> child);

  void draw(Renderer& engine) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
  void handle(const Event& event) override;

 private:
  std::function<void()> onClick;
};

namespace ui {
unique_ptr<WButton> button(WButtonOption option, unique_ptr<IElement> child);
}
