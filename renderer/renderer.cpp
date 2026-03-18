
#include "renderer.hpp"

#include <DWrite.h>
#include <d2d1.h>
#include <d2d1helper.h>
#include <dwrite_3.h>
#include <intsafe.h>
#include <wincodec.h>
#include <wrl/client.h>

void Renderer::drawRect(Rect rc, uint32_t color) {
  target->FillRectangle(
      D2D1::RectF(rc.x, rc.y, rc.right(), rc.bottom()),
      getBrush(color)
  );
};

void Renderer::drawClipped(Rect rc, std::function<void()> drawFunc) {
  target->PushAxisAlignedClip(
      D2D1::RectF(rc.x, rc.y, rc.right(), rc.bottom()),
      D2D1_ANTIALIAS_MODE_ALIASED
  );
  drawFunc();
  target->PopAxisAlignedClip();
}

void Renderer::drawCircle(Circle circle, uint32_t color) {
  target->FillEllipse(
      D2D1::Ellipse({circle.center.x, circle.center.y}, circle.rx, circle.ry),
      getBrush(color)
  );
};

void Renderer::drawOutlineCircle(
    Circle circle,
    uint32_t color,
    float strokeWidth
) {
  target->DrawEllipse(
      D2D1::Ellipse({circle.center.x, circle.center.y}, circle.rx, circle.ry),
      getBrush(color),
      strokeWidth
  );
};

void Renderer::drawGeometry(const PathBlueprint& pb, Size size, Offset offset) {
  ComPtr<ID2D1PathGeometry> geom;
  if (auto it = geometryCache.find(pb.id); it != geometryCache.end()) {
    geom = it->second;
  } else {
    if (pb.commands.empty() || pb.commands[0].type != PathType::M) return;

    factory->CreatePathGeometry(geom.GetAddressOf());
    ComPtr<ID2D1GeometrySink> sink;
    geom->Open(sink.GetAddressOf());

    // Inisialisasi awal
    Offset lastPoint = {pb.commands[0].params[0], pb.commands[0].params[1]};
    sink->BeginFigure({lastPoint.x, lastPoint.y}, D2D1_FIGURE_BEGIN_FILLED);
    bool isFigureOpen = true;

    for (size_t i = 1; i < pb.commands.size(); i++) {
      auto& cmd = pb.commands[i];
      switch (cmd.type) {
        case PathType::M: {
          if (isFigureOpen) {
            sink->EndFigure(D2D1_FIGURE_END_OPEN);
          }
          lastPoint = {cmd.params[0], cmd.params[1]};
          sink->BeginFigure(
              {lastPoint.x, lastPoint.y},
              D2D1_FIGURE_BEGIN_FILLED
          );
          isFigureOpen = true;
          break;
        }
        case PathType::L: {
          lastPoint = {cmd.params[0], cmd.params[1]};
          sink->AddLine({lastPoint.x, lastPoint.y});
          break;
        }
        case PathType::H: {
          lastPoint.x = cmd.params[0];  // Update X
          sink->AddLine({lastPoint.x, lastPoint.y});
          break;
        }
        case PathType::V: {
          lastPoint.y = cmd.params[0];  // Update Y (Gunakan params[0]!)
          sink->AddLine({lastPoint.x, lastPoint.y});
          break;
        }
        case PathType::Z: {
          if (isFigureOpen) {
            sink->EndFigure(D2D1_FIGURE_END_CLOSED);
            isFigureOpen = false;
          }
          break;
        }
      }
    }

    if (isFigureOpen) {
      sink->EndFigure(D2D1_FIGURE_END_OPEN);
    }
    sink->Close();
  }

  // 1. Ambil ukuran target (layar/window) saat ini

  // 2. Buat matrix scaling: x dikali lebar, y dikali tinggi
  // Rumus: x' = x * width, y' = y * height
  D2D1_MATRIX_3X2_F scaleMatrix =
      D2D1::Matrix3x2F::Scale(size.width, size.height);
  D2D1_MATRIX_3X2_F transMatrix =
      D2D1::Matrix3x2F::Translation(offset.x, offset.y);

  D2D1_MATRIX_3X2_F finalMat = scaleMatrix * transMatrix;

  // 3. Simpan matrix lama (biar nggak ngerusak gambar lain setelah ini)
  D2D1_MATRIX_3X2_F oldMatrix;
  target->GetTransform(&oldMatrix);

  // 4. Terapkan matrix baru
  target->SetTransform(finalMat * oldMatrix);

  // 5. Gambar! Sekarang koordinat 1.0 bakal otomatis jadi lebar layar
  float strokeWidth =
      1.5f / (size.width > size.height ? size.width : size.height);
  target->DrawGeometry(geom.Get(), getBrush(0xff000000), strokeWidth);

  // 6. Kembalikan ke matrix semula
  target->SetTransform(oldMatrix);
}

ID2D1SolidColorBrush* Renderer::getBrush(uint32_t hex) {
  auto [it, inserted] = brushCache.try_emplace(hex, nullptr);

  ComPtr<ID2D1SolidColorBrush> brush;
  if (inserted) {
    HRESULT hr = target->CreateSolidColorBrush(HexToColorF(hex), &brush);
    if (FAILED(hr)) {
      brushCache.erase(it);
      return defaultBrush.Get();
    }
    it->second = brush;
  }
  return it->second.Get();
}

void Renderer::drawText(
    IDWriteTextLayout* layout,
    const Offset& pos,
    uint32_t color
) {
  target->DrawTextLayout(
      D2D1_POINT_2F(pos.x, pos.y),
      (IDWriteTextLayout*)layout,
      getBrush(color),
      D2D1_DRAW_TEXT_OPTIONS_ENABLE_COLOR_FONT
  );
};

void Renderer::drawPolyLine(const vector<Point>& points, bool closed) {
  PathBuilder builder;
  if (points.size() < 2) return;

  builder.m(points[0]);

  for (size_t i = 1; i < points.size(); i++) {
    builder.l(points[i]);
  }

  if (closed) builder.z();

  drawPath(builder.build());
};

void Renderer::drawPath(const PathBlueprint& pb) {
  drawGeometry(pb, {1.0f, 1.0f}, {0.0f, 0.0f});
};
void Renderer::drawBitmap(IWICBitmapFrameDecode* frame, Rect rect) {
  if (!frame || !target) return;

  auto it = bitmapCache.find(frame);
  if (it == bitmapCache.end()) {
    ComPtr<IWICFormatConverter> converter;
    HRESULT hr = imgFactory->CreateFormatConverter(converter.GetAddressOf());
    if (FAILED(hr)) {
      ShowError(L"error creating format converter");
      return;
    }
    hr = converter->Initialize(
        frame,
        GUID_WICPixelFormat32bppPBGRA,
        WICBitmapDitherTypeNone,
        nullptr,
        0.0,
        WICBitmapPaletteTypeCustom
    );
    if (FAILED(hr)) {
      ShowError(L"error initializing format converter");
      return;
    }

    ComPtr<ID2D1Bitmap> d2dBitmap;
    hr = target->CreateBitmapFromWicBitmap(converter.Get(), NULL, d2dBitmap.GetAddressOf());
    if (FAILED(hr)) {
      ShowError(L"error creating d2d bitmap");
      return;
    }
    bitmapCache[frame] = d2dBitmap;
    it = bitmapCache.find(frame);
  }

  if (it != bitmapCache.end() && it->second) {
    target->DrawBitmap(
        it->second.Get(),
        D2D1::RectF(rect.x, rect.y, rect.right(), rect.bottom())
    );
  }
};

HRESULT Renderer::init() {
  HRESULT hr = D2D1CreateFactory(
      D2D1_FACTORY_TYPE_SINGLE_THREADED,
      factory.GetAddressOf()
  );
  if (FAILED(hr)) return hr;

  return CoCreateInstance(
      CLSID_WICImagingFactory,
      NULL,
      CLSCTX_INPROC_SERVER,
      IID_PPV_ARGS(imgFactory.GetAddressOf())
  );
};

HRESULT Renderer::ensureTarget(HWND hwnd) {
  RECT rc;
  GetClientRect(hwnd, &rc);

  if (!target) {
    HRESULT hr = factory->CreateHwndRenderTarget(
        D2D1::RenderTargetProperties(),
        D2D1::HwndRenderTargetProperties(
            hwnd,
            D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top)
        ),
        target.GetAddressOf()
    );
    if (FAILED(hr)) return hr;
    return target->CreateSolidColorBrush(
        D2D1::ColorF(D2D1::ColorF::Black),
        &defaultBrush
    );
  }

  return target->Resize(D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top));
}
