#include "image.hpp"

#include <intsafe.h>
#include <wrl/client.h>

void WImage::draw(Renderer& engine) { engine.drawBitmap(frame.Get(), rect); }

void WImage::layout(Offset position, Size availableSize) {
  IElement::layout(position);

  auto decoder = ImageCache::Get().getDecoder(path, source);

  decoder->GetFrame(0, frame.GetAddressOf());
  UINT w, h;
  frame->GetSize(&w, &h);
  if (rect.w < 0 && rect.h < 0) {
    rect.setSize({(float)w, (float)h});
  } else if (rect.w >= 0 && rect.h < 0) {
    float div = w / rect.w;
    rect.setSize({rect.w, h / div});
  } else if (rect.w < 0 && rect.h >= 0) {
    float div = h / rect.h;
    rect.setSize({w / div, rect.h});
  }
}

WImage::WImage(
    std::wstring path,
    ImageSource source,
    const WImageOption& option
)
    : path(path), source(source) {
  rect.setSize({option.width, option.height});
}

namespace ui {
unique_ptr<WImage> imageFile(std::wstring path, const WImageOption& option) {
  return make_unique<WImage>(path, ImageSource::FILE, option);
}

unique_ptr<WImage> imageNetwork(std::wstring url, const WImageOption& option) {
  return make_unique<WImage>(url, ImageSource::NETWORK, option);
}
}

// todo: perbaiki/rapihin implementasi image, messy banget
