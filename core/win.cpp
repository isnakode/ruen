#include <windows.h>

#include "FontCache.hpp"
#include "../element/BaseElement.hpp"
#include "../renderer/renderer.hpp"
#include "core.hpp"
#include "types.hpp"

LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int) {
  constexpr wchar_t main_class[] = L"main_class";
  SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

  HRESULT hr = CoInitializeEx(
      nullptr,
      COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE
  );
  if (FAILED(hr)) {
    MessageBoxW(nullptr, L"gagal", L"5", MB_OKCANCEL);
    return 0;  // biar error
  }
  
  FontCache::instance().init();

  WNDCLASSW wc{};
  wc.lpszClassName = main_class;
  wc.cbClsExtra = sizeof(wc);
  wc.hInstance = hInst;
  wc.lpfnWndProc = WndProc;
  wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(IDC_ARROW));

  RegisterClassW(&wc);

  HWND hwnd = CreateWindowExW(
      0,
      main_class,
      L"judul",
      WS_OVERLAPPEDWINDOW | WS_VISIBLE | WS_MAXIMIZE,
      CW_USEDEFAULT,
      CW_USEDEFAULT,
      CW_USEDEFAULT,
      CW_USEDEFAULT,
      nullptr,
      nullptr,
      hInst,
      nullptr
  );

  if (!hwnd) return 0;

  ShowWindow(hwnd, SW_MAXIMIZE);

  MSG msg{};
  while (GetMessageW(&msg, nullptr, 0, 0)) {
    TranslateMessage(&msg);
    DispatchMessageW(&msg);
  }

  CoUninitialize();
  return 0;
}

enum class MouseState { release, hold };

struct App {
  Renderer engine;
  unique_ptr<IElement> root;
  IElement* currentHit = nullptr;
  IElement* focusedElement = nullptr;
};

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  switch (msg) {
    case WM_CREATE: {
      auto app = make_unique<App>();

      if (FAILED(app->engine.init())) {
        MessageBoxW(nullptr, L"gagal", L"1", MB_OKCANCEL);
        return 0;
      }

      app->root = startApp();
      app->root->layout({0, 0});

      SetWindowLongPtrW(hwnd, GWLP_USERDATA, (LONG_PTR)app.release());
      return 0;
    }
    case WM_MOUSEMOVE: {
      App* app = reinterpret_cast<App*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
      float dpi = float(GetDpiForWindow(hwnd));
      float dpiScale = dpi / USER_DEFAULT_SCREEN_DPI;
      float x = LOWORD(lParam) / dpiScale;
      float y = HIWORD(lParam) / dpiScale;
      if (auto hit = app->currentHit) {
        auto event = MouseEvent(x, y, MouseButton::LEFT);
        event.type = EventType::MouseMove;
        hit->handle(event);
        auto rc = RECT{
            (long)(hit->rect.x * dpiScale),
            (long)(hit->rect.y * dpiScale),
            (long)(hit->rect.right() * dpiScale),
            (long)(hit->rect.bottom() * dpiScale)
        };
        if (hit->isDirty) {
          InvalidateRect(hwnd, &rc, FALSE);
          hit->isDirty = false;
        }
      }
      return 0;
    }
    case WM_LBUTTONDOWN: {
      App* app = reinterpret_cast<App*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
      const float dpi = static_cast<float>(GetDpiForWindow(hwnd));
      const float dpiScale = dpi / USER_DEFAULT_SCREEN_DPI;
      const float x = LOWORD(lParam) / dpiScale;
      const float y = HIWORD(lParam) / dpiScale;

      if (const auto hit = app->root->hitTest({x, y})) {
        app->currentHit = hit;

        if (app->focusedElement != hit) {
          if (app->focusedElement) {
            Event blurEvent;
            blurEvent.type = EventType::FocusLost;
            blurEvent.category = EventCategory::Focus;
            app->focusedElement->handle(blurEvent);
            if (app->focusedElement->isDirty) {
               InvalidateRect(hwnd, NULL, FALSE);
               app->focusedElement->isDirty = false;
            }
          }
          app->focusedElement = hit;
          Event focusEvent;
          focusEvent.type = EventType::FocusGained;
          focusEvent.category = EventCategory::Focus;
          hit->handle(focusEvent);
        }

        auto event = MouseEvent(x, y, MouseButton::LEFT);
        event.type = EventType::MouseDown;
        hit->handle(event);
        const auto rc = RECT{
            static_cast<long>(hit->rect.x * dpiScale),
            static_cast<long>(hit->rect.y * dpiScale),
            static_cast<long>(hit->rect.right() * dpiScale),
            static_cast<long>(hit->rect.bottom() * dpiScale)
        };
        if (hit->isDirty) {
          InvalidateRect(hwnd, &rc, FALSE);
          hit->isDirty = false;
        }
      } else {
        if (app->focusedElement) {
          Event blurEvent;
          blurEvent.type = EventType::FocusLost;
          blurEvent.category = EventCategory::Focus;
          app->focusedElement->handle(blurEvent);
          if (app->focusedElement->isDirty) {
             InvalidateRect(hwnd, NULL, FALSE);
             app->focusedElement->isDirty = false;
          }
          app->focusedElement = nullptr;
        }
      }
      return 0;
    }
    case WM_LBUTTONUP: {
      App* app = reinterpret_cast<App*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
      app->currentHit = nullptr;
      return 0;
    }
    case WM_KEYDOWN: {
      App* app = reinterpret_cast<App*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
      if (app && app->focusedElement) {
        KeyEvent event(wParam, (lParam & 0x40000000) != 0);
        event.type = EventType::KeyDown;
        app->focusedElement->handle(event);
        if (app->focusedElement->isDirty) {
          InvalidateRect(hwnd, NULL, FALSE);
          app->focusedElement->isDirty = false;
        }
      }
      return 0;
    }
    case WM_CHAR: {
      App* app = reinterpret_cast<App*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
      if (app && app->focusedElement) {
        CharEvent event(static_cast<wchar_t>(wParam));
        app->focusedElement->handle(event);
        if (app->focusedElement->isDirty) {
          InvalidateRect(hwnd, NULL, FALSE);
          app->focusedElement->isDirty = false;
        }
      }
      return 0;
    }
    case WM_SIZE: {
      App* app = reinterpret_cast<App*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));

      if (FAILED(app->engine.ensureTarget(hwnd))) {
        MessageBoxW(nullptr, L"gagal", L"2", MB_OKCANCEL);
        return 0;
      }

      if (app && app->root) {
        RECT rect;
        GetClientRect(hwnd, &rect);
        float dpi = float(GetDpiForWindow(hwnd));
        float dpiScale = dpi / USER_DEFAULT_SCREEN_DPI;
        Size size = { (rect.right - rect.left) / dpiScale, (rect.bottom - rect.top) / dpiScale };
        app->root->layout({0, 0}, size);

        // Force the window to repaint when resizing,
        // especially when sizing down where parts are clipped and usually ignored.
        InvalidateRect(hwnd, NULL, FALSE);
      }

      return 0;
    }
    case WM_PAINT: {
      App* app = reinterpret_cast<App*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
      if (FAILED(app->engine.ensureTarget(hwnd))) {
        MessageBoxW(nullptr, L"gagal", L"3", MB_OKCANCEL);
        return 0;
      }
      PAINTSTRUCT ps;
      BeginPaint(hwnd, &ps);

      app->engine.render([&](Renderer& e) { app->root->draw(e); });

      EndPaint(hwnd, &ps);
      return 0;
    }
    case WM_DESTROY: {
      App* app = reinterpret_cast<App*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
      delete app;
      PostQuitMessage(0);
      return 0;
    }
  }

  return DefWindowProcW(hwnd, msg, wParam, lParam);
}
