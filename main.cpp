
#include <memory>

#include "element/BaseElement.hpp"
#include "element/flex/flex.hpp"
#include "element/flow/flow.hpp"
#include "element/image/image.hpp"
#include "element/surface/surface.hpp"

unique_ptr<IElement> startApp() {
  return ui::row(
      ui::surface({.width = 100, .height = 80, .color = 0xff5e6ecf}),
      ui::surface({.width = 100, .height = 30, .color = 0xff333333}),
      ui::flex(2, ui::imageFile(L"assets/GalleryHeaderImage.png", {})),
      ui::surface({.width = 100, .height = 80, .color = 0xff333333})
  );  //
}
