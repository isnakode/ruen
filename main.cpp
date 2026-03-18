
#include <memory>

#include "element/BaseElement.hpp"
#include "element/flow/flow.hpp"
#include "element/surface/surface.hpp"
#include "element/flex/flex.hpp"

unique_ptr<IElement> startApp() {
  return ui::row(
      ui::surface({.width = 100, .height = 80, .color = 0xff5e6ecf}),
      ui::flex(2, ui::surface({.color = 0xff111111})),
      ui::surface({.width = 100, .height = 30, .color = 0xff333333}),
      ui::flex(1, ui::surface({.color = 0xff5e6ecf})),
      ui::surface({.width = 100, .height = 80, .color = 0xff333333})
  );  //
}
