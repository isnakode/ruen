#pragma once
#include "../../core/ImageCache.hpp"
#include "../BaseElement.hpp"

struct WImageOption {
  float width = SIZE_AUTO;
  float height = SIZE_AUTO;
};

struct WImage : IElement {
  std::wstring path;
  ImageSource source;
  ComPtr<IWICBitmapFrameDecode> frame;
  WImageOption option;

  WImage(std::wstring path, ImageSource source, const WImageOption& option);

  void draw(Renderer& engine) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
};

namespace ui {
unique_ptr<WImage> imageFile(std::wstring path, const WImageOption& option);
unique_ptr<WImage> imageNetwork(std::wstring url, const WImageOption& option);
}
