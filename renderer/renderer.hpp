#pragma once

#include "../core/PathBuilder.hpp"
#include "../core/pch.hpp"

inline D2D1::ColorF HexToColorF(uint32_t fullHex) {
  float a = ((fullHex >> 24) & 0xFF) / 255.0f;
  uint32_t rgb = fullHex & 0xFFFFFF;
  return D2D1::ColorF(rgb, a);
}

class Renderer {
  ComPtr<ID2D1Factory> factory;
  ComPtr<IWICImagingFactory> imgFactory;
  ComPtr<IDWriteFactory> dwFactory;
  ComPtr<ID2D1HwndRenderTarget> target;
  ComPtr<ID2D1SolidColorBrush> defaultBrush;
  unordered_map<size_t, ComPtr<ID2D1SolidColorBrush>> brushCache;
  unordered_map<size_t, ComPtr<ID2D1PathGeometry>> geometryCache;
  unordered_map<IWICBitmapFrameDecode*, ComPtr<ID2D1Bitmap>> bitmapCache;

  ID2D1SolidColorBrush* getBrush(uint32_t hex);

 public:
  HRESULT init();
  HRESULT ensureTarget(HWND hwnd);
  HRESULT resize(int width, int height);

  template <typename F>
  HRESULT render(F&& fn) {
    target->BeginDraw();
    target->Clear(D2D1::ColorF(D2D1::ColorF::White));
    fn(*this);
    return target->EndDraw();
  }

  void drawRect(Rect rc, uint32_t color);
  void drawClipped(Rect rc, std::function<void()> drawFunc);
  void popClip();
  void drawText(IDWriteTextLayout* layout, const Offset& pos, uint32_t color);
  void drawCircle(Circle circle, uint32_t color);
  void drawOutlineCircle(Circle circle, uint32_t color, float strokeWidth);

  void drawGeometry(const PathBlueprint& pb, Size size, Offset offset);
  void drawLine(Offset start, Offset end) {}
  void drawPolyLine(const vector<Point>& points, bool closed);
  void drawPath(const PathBlueprint& pb);
  void drawBitmap(IWICBitmapFrameDecode* frame, Rect rect);
};
