#include "image.hpp"

#include <intsafe.h>
#include <wrl/client.h>
#include <algorithm>

void WImage::draw(Renderer& engine) { engine.drawBitmap(frame.Get(), rect); }

void WImage::layout(Offset position, Size availableSize) {
  IElement::layout(position);

  auto decoder = ImageCache::Get().getDecoder(path, source);

  decoder->GetFrame(0, frame.GetAddressOf());
  UINT w, h;
  frame->GetSize(&w, &h);

  float targetW = rect.w;
  float targetH = rect.h;

  // Apply available constraints if dimensions are unset
  if (targetW < 0 && availableSize.width != SIZE_AUTO) {
      targetW = availableSize.width;
  }
  if (targetH < 0 && availableSize.height != SIZE_AUTO) {
      targetH = availableSize.height;
  }

  // Calculate final layout based on provided constraints
  if (targetW < 0 && targetH < 0) {
    rect.setSize({(float)w, (float)h});
  } else if (targetW >= 0 && targetH < 0) {
    float div = w / targetW;
    rect.setSize({targetW, h / div});
  } else if (targetW < 0 && targetH >= 0) {
    float div = h / targetH;
    rect.setSize({w / div, targetH});
  } else {
      // Both targetW and targetH are defined, either by option or flex layout
      // We should fit the image inside while keeping aspect ratio, or stretch.
      // Typically an image should fill the container if both are set, or use an object-fit equivalent.
      // We'll just set it to the target size for now so it fully respects flex boundaries.
      rect.setSize({targetW, targetH});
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
