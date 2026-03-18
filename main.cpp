#include <memory>

#include "element/BaseElement.hpp"
#include "element/flex/flex.hpp"
#include "element/flow/flow.hpp"
#include "element/image/image.hpp"
#include "element/surface/surface.hpp"
#include "element/flex/flex.hpp"
#include "element/text/text.hpp"
#include "element/padding/padding.hpp"
#include "element/input/input.hpp"
#include "element/placeholder/placeholder.hpp"
#include "element/icon/icon.hpp"

// Utility to create sidebar items
unique_ptr<IElement> SidebarItem(std::wstring label, IconID iconId, bool selected = false) {
  uint32_t bgColor = selected ? 0xffeaeaea : 0xfff3f3f3;
  uint32_t textColor = 0xff000000;

  return ui::padding(
    {8, 4},
    ui::surface(
      {.height = 36, .color = bgColor},
      ui::padding(
        {12, 0},
        ui::row(
          ui::padding({0, 8, 12, 0}, ui::icon(iconId)),
          ui::padding({0, 8, 0, 0}, ui::text(label, {.fontSize = 14.0f, .color = textColor}))
        )
      )
    )
  );
}

// Utility to create a card
unique_ptr<IElement> Card(std::wstring title, std::wstring desc, IconID iconId) {
  return ui::surface(
    {.height = 140, .color = 0xffffffff},
    ui::padding(
      {16, 16},
      ui::column(
        ui::icon(iconId),
        ui::padding({0, 12, 0, 4}, ui::text(title, {.fontSize = 16.0f, .color = 0xff000000})),
        ui::flex(1, ui::text(desc, {.fontSize = 12.0f, .color = 0xff555555}))
      )
    )
  );
}

unique_ptr<IElement> startApp() {
  // Title bar
  auto titleBar = ui::surface(
    {.height = 40, .color = 0xfff3f3f3},
    ui::row(
      ui::padding({16, 10, 0, 0}, ui::icon(IconID::Checkmark)), // Mock logo
      ui::padding({8, 10, 0, 0}, ui::text(L"WinUI 3 Gallery", {.fontSize = 12.0f})),
      ui::flex(1,
        ui::padding(
          {0, 6},
          ui::row(
             ui::flex(1, ui::surface({.color = 0x00ffffff})), // spacer
             ui::input({.width = 400, .height = 28, .placeholder = L"Search controls and samples...", .fontSize = 12.0f}),
             ui::flex(1, ui::surface({.color = 0x00ffffff}))  // spacer
          )
        )
      )
    )
  );

  // Sidebar
  auto sidebar = ui::surface(
    {.width = 240, .color = 0xfff3f3f3},
    ui::column(
      SidebarItem(L"Home", IconID::Checkmark, true),
      SidebarItem(L"Fundamentals", IconID::Checkmark),
      SidebarItem(L"Design", IconID::Checkmark),
      SidebarItem(L"Accessibility", IconID::Checkmark),
      ui::padding({16, 16, 0, 8}, ui::text(L"Controls", {.fontSize = 12.0f, .color = 0xff888888})),
      SidebarItem(L"All", IconID::Checkmark),
      SidebarItem(L"Basic input", IconID::Checkmark),
      SidebarItem(L"Collections", IconID::Checkmark),
      SidebarItem(L"Date & time", IconID::Checkmark),
      SidebarItem(L"Dialogs & flyouts", IconID::Checkmark),
      SidebarItem(L"Layout", IconID::Checkmark),
      SidebarItem(L"Media", IconID::Checkmark)
    )
  );

  // Main Content
  auto mainContent = ui::flex(1,
    ui::surface(
      {.color = 0xfffafafa},
      ui::column(
        // Hero banner
        ui::surface(
          {.height = 200, .color = 0xffe6f0ff},
          ui::padding(
            {40, 40},
            ui::column(
              ui::text(L"Windows App SDK 1.8", {.fontSize = 14.0f, .color = 0xff333333}),
              ui::padding({0, 8, 0, 0}, ui::text(L"WinUI 3 Gallery", {.fontSize = 32.0f, .color = 0xff000000}))
            )
          )
        ),
        // Cards row
        ui::padding(
          {40, 20},
          ui::row(
            ui::flex(1, Card(L"Getting started", L"Get started with WinUI and explore detailed documentation.", IconID::Checkmark)),
            ui::padding({16, 0}, ui::surface({.width = 16, .height = 1, .color = 0x00000000})), // spacer
            ui::flex(1, Card(L"Design", L"Guidelines and toolkits for creating stunning WinUI experiences.", IconID::Checkmark)),
            ui::padding({16, 0}, ui::surface({.width = 16, .height = 1, .color = 0x00000000})), // spacer
            ui::flex(1, Card(L"WinUI on GitHub", L"Explore the WinUI source code and repository.", IconID::Checkmark)),
            ui::padding({16, 0}, ui::surface({.width = 16, .height = 1, .color = 0x00000000})), // spacer
            ui::flex(1, Card(L"Community Toolkit", L"A collection of helper functions, controls, and app services.", IconID::Checkmark))
          )
        )
      )
    )
  );

  // App Layout
  return ui::column(
    titleBar,
    ui::flex(1,
      ui::row(
        sidebar,
        mainContent
      )
    )
  );
}
