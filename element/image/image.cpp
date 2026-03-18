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

    // Size the container bounds exactly to the flex bounds requested
    rect.setSize({targetW, targetH});

    // Note: To draw the image centered and scaled within these bounds, we rely on the Renderer
    // to map it properly. For now, we will just set the rect to the constrained bounds.
    // D2D1 DrawBitmap stretches the image by default to the destination rectangle.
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
