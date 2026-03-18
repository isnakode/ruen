#include <DWrite.h>
#include <wrl/client.h>

#include <string>
#include <unordered_map>

#include "../core/types.hpp"

using Microsoft::WRL::ComPtr;

class FontCache {
 public:
  static FontCache& instance();

  void init();

  IDWriteTextFormat* getFormat(
      const std::wstring& fontName,
      float fontSize = 20,
      FontWeight weight = FontWeight::Normal
  );

  ComPtr<IDWriteTextLayout> createLayout(
      const std::wstring& text,
      const std::wstring& fontName,
      float fontSize
  );

 private:
  ComPtr<IDWriteFactory> factory;
  std::unordered_map<size_t, ComPtr<IDWriteTextFormat>> cache;
};
