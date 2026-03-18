#pragma once

#include <d2d1.h>
#include <wrl/client.h>

#include "../BaseElement.hpp"

enum class TextAlign { Left, Center, Right, Justify };
enum class TextWrap { None, Break, WhiteSpace };

struct WTextOption {
  float fontSize{14.0f};
  TextWrap wrapMode{TextWrap::WhiteSpace};
  TextAlign alignment{TextAlign::Left};
  uint32_t color{0xff000000};
};

struct WText : IElement {
  std::wstring text;
  WTextOption option;

  WText( std::wstring text, WTextOption option);

  Size measure(Size availableSize) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
  void draw(Renderer& engine) override;

 private:
  ComPtr<IDWriteTextLayout> cachedLayout;
};
namespace ui {
unique_ptr<WText> text( std::wstring text, WTextOption option);
unique_ptr<WText> text( std::wstring text);
}