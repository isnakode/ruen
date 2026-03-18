#pragma once
#include <functional>
#include <string>

#include "../BaseElement.hpp"
#include "../../core/event.hpp"

struct WInputOption {
  float width = 200;
  float height = 40;
  std::wstring placeholder = L"Enter text...";
  float fontSize = 14.0f;
  uint32_t textColor = 0xff000000;
  uint32_t placeholderColor = 0xff888888;
  uint32_t bgColor = 0xffffffff;
  uint32_t borderColor = 0xffcccccc;
  uint32_t focusedBorderColor = 0xff5e6ecf;

  std::function<void(std::wstring text)> onChange = nullptr;
};

struct WInput : IElement {
  std::wstring text;
  bool isFocused = false;
  WInputOption option;

  WInput(WInputOption option, std::wstring initialText);

  void draw(Renderer& engine) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
  void handle(const Event& event) override;

 private:
  ComPtr<IDWriteTextLayout> cachedLayout;
  ComPtr<IDWriteTextLayout> placeholderLayout;

  void updateLayout();
};

namespace ui {
unique_ptr<WInput> input(WInputOption option, std::wstring text = L"");
unique_ptr<WInput> input(std::wstring text = L"");
}
