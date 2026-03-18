#include "ImageCache.hpp"

#include <Windows.h>
#include <wincodec.h>
#include <wrl/client.h>

#include <cstdio>
#include <string>

#include "types.hpp"
#include "utility.hpp"

ImageCache& ImageCache::Get() {
  static ImageCache instance;
  return instance;
}

ImageCache::ImageCache() {
  CoCreateInstance(
      CLSID_WICImagingFactory,
      nullptr,
      CLSCTX_INPROC_SERVER,
      IID_PPV_ARGS(&factory)
  );
}

ComPtr<IWICBitmapDecoder>
ImageCache::getDecoder(std::wstring path, ImageSource source) {
  size_t key = 0;
  HashUtils::combineAll(key, path, int(source));

  auto [it, inserted] = cache.try_emplace(key);

  if (factory.Get() == nullptr) {
    ShowError(L"factory gagal create");
  }

  if (inserted) {
    ComPtr<IWICBitmapDecoder> decoder;
    HRESULT hr = factory->CreateDecoderFromFilename(
        path.c_str(),
        nullptr,
        GENERIC_READ,
        WICDecodeMetadataCacheOnDemand,
        decoder.GetAddressOf()
    );
    if (FAILED(hr)) {
      wchar_t buf[256];
      // Ini fungsi sakti Windows buat nerjemahin kode error jadi teks
      FormatMessageW(
          FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
          NULL,
          hr,
          MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
          buf,
          (sizeof(buf) / sizeof(wchar_t)),
          NULL
      );

      wchar_t finalMsg[512];
      swprintf_s(finalMsg, L"Error: 0x%08X\nMessage: %s", hr, buf);
      ShowError(finalMsg);
    }
    it->second = decoder;
  }
  return it->second;
}

// if (source == ImageSource::FILE) {

// } else {
//   IStream* stream = nullptr;

//   // todo: check hr result
//   URLOpenBlockingStream(nullptr, path.c_str(), &stream, 0, nullptr);
//   factory->CreateDecoderFromStream(
//       stream,
//       nullptr,
//       WICDecodeMetadataCacheOnDemand,
//       decoder.GetAddressOf()
//   );
// }
