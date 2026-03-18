#pragma once

#include <d2d1.h>
#include <wrl/client.h>

#include <array>

#include "PathBuilder.hpp"
using Microsoft::WRL::ComPtr;

enum class IconID { Checkmark, Menu, Home, Dashboard, _MAX_ITEMS };
namespace IconRegistry {

PathBlueprint Get(IconID id);

}  // namespace IconRegistry

class Icon {
  std::array<ComPtr<ID2D1Geometry>, static_cast<int>(IconID::_MAX_ITEMS)> icons;

 public:
  static Icon& Instance() {
    static Icon icon;
    return icon;
  }

  ComPtr<ID2D1Geometry> get(IconID id) { return icons[static_cast<int>(id)]; }
};
