#include "icons.hpp"

#include "PathBuilder.hpp"

namespace IconRegistry {

PathBlueprint Get(IconID id) {
  PathBuilder b;
  switch (id) {
    case IconID::Checkmark:
      return b.m({.2, .55}).l({.4, .7}).l({.8, .35}).build();
    case IconID::Dashboard:
      return b.m({.1, .1})
          .h(.4)
          .v(.4)
          .h(.1)
          .z()
          .m({.6, .1})
          .h(.9)
          .v(.4)
          .h(.6)
          .z()
          .m({.1, .6})
          .h(.4)
          .v(.9)
          .h(.1)
          .z()
          .m({.6, .6})
          .h(.9)
          .v(.9)
          .h(.6)
          .z()
          .build();
    case IconID::Home:
      return b.m({.1, .4})
          .l({.5, .1})
          .l({.9, .4})
          .l({.9, .9})
          .l({.6, .9})
          .l({.6, .6})
          .l({.4, .6})
          .l({.4, .9})
          .l({.1, .9})
          .z()
          .build();
    case IconID::Menu:
      return b.m({.1, .3})
          .l({.9, .3})
          .m({.1, .5})
          .l({.9, .5})
          .m({.1, .7})
          .l({.9, .7})

          .build();
    case IconID::_MAX_ITEMS:
      break;
  }
  return {};
}

}  // namespace IconRegistry