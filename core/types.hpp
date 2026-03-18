#pragma once

constexpr float SIZE_AUTO = -1.0f;

#include "pch.hpp"

struct Offset {
  float x;
  float y;
};

struct Size {
  float width;
  float height;

  static Size Auto() { return Size{SIZE_AUTO, SIZE_AUTO}; };

  Size operator+(const Size& size) {
    return Size(width + size.width, height + size.height);
  }
};

struct PaddingData {
  int left, top, right, bottom;

  PaddingData(int all) : left(all), top(all), right(all), bottom(all) {}
  PaddingData(int horizontal, int vertical)
      : left(horizontal), top(vertical), right(horizontal), bottom(vertical) {}
  PaddingData(int left, int top, int right, int bottom)
      : left(left), top(top), right(right), bottom(bottom) {}
};

using Point = Offset;

struct Rect {
  float x, y, w, h;

  // Helper sakti supaya fungsi draw kamu bersih
  float left() const { return x; }
  float right() const { return x + w; }
  float top() const { return y; }
  float bottom() const { return y + h; }
  Size size() const { return {w, h}; }
  Offset position() const { return {x, y}; }
  float centerX() const { return x + w / 2.0f; }
  float centerY() const { return y + h / 2.0f; }

  void setSize(Size size) {
    w = size.width;
    h = size.height;
  }
  void setSize(float size) {
    w = size;
    h = size;
  }

  void setPosition(Offset position) {
    x = position.x;
    y = position.y;
  }

  Offset center() const { return {centerX(), centerY()}; }
};

struct Circle {
  Offset center;
  float rx, ry;

  Circle(Offset center, float radius)
      : center(center), rx(radius), ry(radius) {}

  Circle(Offset center, float radiusX, float radiusY)
      : center(center), rx(radiusX), ry(radiusY) {}

  Size size() const { return Size(rx * 2, ry * 2); }
};

enum class FontWeight : int {
  Thin = 100,
  ExtraLight = 200,
  Light = 300,
  Normal = 400,  // Regular
  Medium = 500,
  SemiBold = 600,
  Bold = 700,
  ExtraBold = 800,
  Black = 900
};

inline void ShowError(const std::wstring& message) {
  MessageBoxW(NULL, message.c_str(), L"Error", MB_ICONERROR | MB_OK);
}
inline void Alert(const std::wstring& message) {
  MessageBoxW(NULL, message.c_str(), L"Error", MB_ICONINFORMATION | MB_OK);
}
