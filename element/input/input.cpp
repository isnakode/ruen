#include "input.hpp"
#include "../../core/FontCache.hpp"

WInput::WInput(WInputOption option, std::wstring initialText) : option(option), text(initialText) {
  rect.setSize({option.width, option.height});
  updateLayout();
}

void WInput::updateLayout() {
  if (text.empty()) {
    placeholderLayout = FontCache::instance().createLayout(option.placeholder, L"segoe ui", option.fontSize);
    cachedLayout = nullptr;
  } else {
    cachedLayout = FontCache::instance().createLayout(text, L"segoe ui", option.fontSize);
    placeholderLayout = nullptr;
  }
}

void WInput::draw(Renderer& engine) {
  // Draw background
  engine.drawRect(rect, option.bgColor);

  // Draw border (assuming we have a way to draw stroke, otherwise fallback to nested rect)
  // For now, let's just do a simple inner rect approach or wait if there's drawOutlineRect.
  // Wait, I will use drawPolyLine as a cheap border hack, or just draw rect over it?
  // Renderer doesn't have drawOutlineRect natively yet, let's just do a 2px shrink if focused.

  uint32_t currentBorder = isFocused ? option.focusedBorderColor : option.borderColor;
  engine.drawRect(rect, currentBorder); // Outer border
  engine.drawRect({rect.x + 1, rect.y + 1, rect.w - 2, rect.h - 2}, option.bgColor); // Inner fill

  Offset textPos = {rect.x + 8.0f, rect.y + (rect.h - option.fontSize) / 2.0f - 2.0f};

  if (cachedLayout) {
    engine.drawText(cachedLayout.Get(), textPos, option.textColor);
  } else if (placeholderLayout) {
    engine.drawText(placeholderLayout.Get(), textPos, option.placeholderColor);
  }

  // Draw cursor if focused
  if (isFocused) {
    float cursorX = textPos.x;
    if (cachedLayout) {
      DWRITE_TEXT_METRICS metrics;
      cachedLayout->GetMetrics(&metrics);
      cursorX += metrics.width;
    }
    engine.drawRect({cursorX, textPos.y, 2.0f, option.fontSize + 4.0f}, option.textColor);
  }
}

void WInput::layout(Offset position, Size availableSize) {
  IElement::layout(position);

  if (option.width < 0 && availableSize.width >= 0) {
    rect.w = availableSize.width;
  }
  if (option.height < 0 && availableSize.height >= 0) {
    rect.h = availableSize.height;
  }
}

void WInput::handle(const Event& event) {
  if (event.type == EventType::MouseDown) {
    isFocused = true;
    isDirty = true;
  }

  if (event.type == EventType::FocusLost) {
    isFocused = false;
    isDirty = true;
  }

  if (isFocused && event.type == EventType::CharInput) {
    const CharEvent* charEvt = static_cast<const CharEvent*>(&event);
    wchar_t c = charEvt->character;

    if (c == L'\b') { // Backspace
      if (!text.empty()) {
        text.pop_back();
        updateLayout();
        isDirty = true;
        if (option.onChange) option.onChange(text);
      }
    } else if (c >= 32) { // Printable characters
      text += c;
      updateLayout();
      isDirty = true;
      if (option.onChange) option.onChange(text);
    }
  }
}

namespace ui {
unique_ptr<WInput> input(WInputOption option, std::wstring text) {
  return make_unique<WInput>(option, text);
}
unique_ptr<WInput> input(std::wstring text) {
  return make_unique<WInput>(WInputOption{}, text);
}
}
