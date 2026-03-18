#include "flex.hpp"

WFlex::WFlex(unique_ptr<IElement> child) { this->child = std::move(child); }

unique_ptr<WFlex> Flex(unique_ptr<IElement> child) {
  return make_unique<WFlex>(std::move(child));
}
