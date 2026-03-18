#include "text.hpp"

#include "../../core/FontCache.hpp"

void WText::draw(Renderer& engine) {
  if (cachedLayout) {
    engine.drawText(cachedLayout.Get(), rect.position(), option.color);
  }
}

Size WText::measure(Size availableSize) {
  return {0,0};
}

void WText::layout(Offset position, Size availableSize) {
  IElement::layout(position);
  DWRITE_TEXT_METRICS metrics;

  cachedLayout =
      FontCache::instance().createLayout(text, L"segoe ui", option.fontSize);

  cachedLayout->GetMetrics(&metrics);
  rect.setSize(
      {std::ceil(metrics.widthIncludingTrailingWhitespace),
       std::ceil(metrics.height)}
  );

  if (option.wrapMode == TextWrap::None) {
  }
}

WText::WText( std::wstring text, WTextOption option):text(std::move(text)),option(option){}

namespace ui {

unique_ptr<WText> text( std::wstring text, WTextOption option) {
  return make_unique<WText>(std::move(text), option);
}
unique_ptr<WText> text( std::wstring text) {
  return make_unique<WText>(std::move(text), WTextOption{});
}

}

