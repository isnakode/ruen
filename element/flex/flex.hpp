#pragma once
#include "../BaseElement.hpp"
#include "../IFlexible.hpp"

struct WFlex : IElement, IFlexible {
  unique_ptr<IElement> child;

  WFlex(unique_ptr<IElement> child);

  void draw(Renderer& engine) override {};
};

unique_ptr<WFlex> Flex(unique_ptr<IElement> child);
