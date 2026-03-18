
#include <memory>

#include "element/BaseElement.hpp"
#include "element/flow/flow.hpp"
#include "element/surface/surface.hpp"

unique_ptr<IElement> startApp() {
  return ui::row(
      ui::surface({.width = 300, .height = 80, .color = 0xff5e6ecf}),
      ui::surface({.width = 300, .height = 80, .color = 0xff5e6ecf}),
      ui::surface({.width = 300, .height = 30, .color = 0xff111111}),
      ui::surface({.width = 300, .height = 230, .color = 0xff111111}),
      ui::surface({.width = 200, .height = 80, .color = 0xff333333})
  );  //
}