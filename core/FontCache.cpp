#include "FontCache.hpp"

#include <Windows.h>
#include <dwrite.h>

#include <cstdlib>
#include <string>

#include "types.hpp"
#include "utility.hpp"

FontCache& FontCache::instance() {
  static FontCache instance;
  return instance;
}
void FontCache::init() {
  HRESULT hr = DWriteCreateFactory(
      DWRITE_FACTORY_TYPE_SHARED,
      __uuidof(IDWriteFactory),
      reinterpret_cast<IUnknown**>(factory.GetAddressOf())
  );
  if (FAILED(hr)) {
    ShowError(L"App need DWrite to function please download DWrite");
    exit(1);
  }
}

ComPtr<IDWriteTextLayout> FontCache::createLayout(
    const std::wstring& text,
    const std::wstring& fontName,
    float fontSize
) {
  auto format = getFormat(fontName, fontSize, FontWeight::Normal);

  ComPtr<IDWriteTextLayout> layout;

  factory->CreateTextLayout(
      text.c_str(),  // Teksnya
      static_cast<UINT32>(text.length()),
      format,
      4096.0f,
      4096.0f,
      &layout
  );

  return layout.Get();
}

IDWriteTextFormat* FontCache::getFormat(
    const std::wstring& fontName,
    float fontSize,
    FontWeight weight
) {
  size_t key = 0;
  HashUtils::combineAll(key, fontName, fontSize, static_cast<int>(weight));

  auto [it, inserted] = cache.try_emplace(key);

  if (inserted) {
    auto createFormat = [&](const wchar_t* name) {
      return factory->CreateTextFormat(
          name,
          nullptr,
          static_cast<DWRITE_FONT_WEIGHT>(weight),
          DWRITE_FONT_STYLE_NORMAL,
          DWRITE_FONT_STRETCH_NORMAL,
          fontSize,
          L"",
          it->second.GetAddressOf()
      );
    };

    if (FAILED(createFormat(fontName.c_str()))) {
      createFormat(L"Arial");
    }
  }
  return it->second.Get();
}
