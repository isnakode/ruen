#include "icon.hpp"

#include "../../core/icons.hpp"

void WIcon::draw(Renderer& engine) {
  engine.drawGeometry(IconRegistry::Get(id), rect.size(), rect.position());
}

WIcon::WIcon(IconID id) : id(id) { rect.setSize({20, 20}); }

unique_ptr<WIcon> Icon(IconID id) { return make_unique<WIcon>(id); }
