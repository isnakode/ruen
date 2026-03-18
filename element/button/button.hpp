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
  uint32_t color;
  unique_ptr<IElement> child;

  WButton(WButtonOption option, unique_ptr<IElement> child);

  void draw(Renderer& engine) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
  void handle(const Event& event) override;

 private:
  std::function<void()> onClick;
};

unique_ptr<WButton> Button(WButtonOption option, unique_ptr<IElement> child);
