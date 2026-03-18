#include "image.hpp"

#include <intsafe.h>
#include <wrl/client.h>
#include <algorithm>

void WImage::draw(Renderer& engine) {
  if (frame) {
    engine.drawBitmap(frame.Get(), rect);
  }
}

void WImage::layout(Offset position, Size availableSize) {
  IElement::layout(position);

  auto decoder = ImageCache::Get().getDecoder(path, source);
  if (!decoder) return; // Fail safely if decoder could not be created

  if (!frame) {
      if (FAILED(decoder->GetFrame(0, frame.ReleaseAndGetAddressOf()))) {
          return; // Fail safely if frame couldn't be decoded
      }
  }

  UINT w = 0, h = 0;
  frame->GetSize(&w, &h);

  if (w == 0 || h == 0) return; // Prevent division by zero

  float targetW = option.width;
  float targetH = option.height;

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
    float div = (float)w / targetW;
    rect.setSize({targetW, (float)h / div});
  } else if (targetW < 0 && targetH >= 0) {
    float div = (float)h / targetH;
    rect.setSize({(float)w / div, targetH});
  } else {
    // Both targetW and targetH are defined. We should fit the image inside the target dimensions, keeping aspect ratio.
    float scaleX = targetW / (float)w;
    float scaleY = targetH / (float)h;
    float scale = std::min(scaleX, scaleY);

    // Calculate aspect-ratio-correct dimensions
    float finalW = w * scale;
    float finalH = h * scale;

    // Center the image within the target layout box if needed
    // (For now, we just fill the box bounding and let D2D1 stretch it,
    // but calculating finalW and finalH prevents unnatural stretching if D2D1
    // uses the exact rect passed to DrawBitmap).
    rect.setSize({targetW, targetH});
  }
}

WImage::WImage(
    std::wstring path,
    ImageSource source,
    const WImageOption& option
)
    : path(path), source(source), option(option) {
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
