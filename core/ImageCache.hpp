#include <DWrite.h>
#include <wincodec.h>

#include <cstddef>
#include <string>
#include <unordered_map>

#include "../core/types.hpp"
#include "../core/utility.hpp"

enum class ImageSource { NETWORK, FILE };

class ImageCache {
 public:
  static ImageCache& Get();

  ComPtr<IWICBitmapDecoder> getDecoder(std::wstring path, ImageSource source);

 private:
  ImageCache();

  ComPtr<IWICImagingFactory> factory;
  std::unordered_map<size_t, ComPtr<IWICBitmapDecoder>> cache;
};
