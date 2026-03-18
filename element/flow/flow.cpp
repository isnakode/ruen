#include "flow.hpp"

void WFlow::draw(Renderer& engine) {
  for (auto& c : children) {
    c->draw(engine);
  }
}

IElement* WFlow::hitTest(Offset offset) {
  for (auto& c : children) {
    if (auto hit = c->hitTest(offset)) return hit;
  }
  return nullptr;
}

void WFlow::layout(Offset pos, Size availableSize) {
  IElement::layout(pos);
  this->rect.setSize({0, 0});

  // Calculate total flex factor and space used by non-flex children
  unsigned int totalFlex = 0;
  float fixedSpace = 0;

  for (auto& c : children) {
    if (c->flex > 0) {
      totalFlex += c->flex;
    } else {
      // Temporary layout to get natural size
      c->layout({0, 0}, Size::Auto());
      if (direction == FlowDirection::Col) {
        fixedSpace += c->rect.h;
      } else {
        fixedSpace += c->rect.w;
      }
    }
  }

  // Calculate space for flex elements
  float spaceForFlex = 0;
  if (totalFlex > 0) {
    if (direction == FlowDirection::Col && availableSize.height != SIZE_AUTO) {
      spaceForFlex = (std::max)(0.0f, availableSize.height - fixedSpace);
    } else if (direction == FlowDirection::Row && availableSize.width != SIZE_AUTO) {
      spaceForFlex = (std::max)(0.0f, availableSize.width - fixedSpace);
    }
  }

  Offset currentChildPos = pos;

  for (auto& c : children) {
    Size childAvailableSize = availableSize;

    if (c->flex > 0) {
      float flexShare = spaceForFlex * (static_cast<float>(c->flex) / totalFlex);
      if (direction == FlowDirection::Col) {
        childAvailableSize.height = flexShare;
      } else {
        childAvailableSize.width = flexShare;
      }

      c->layout(currentChildPos, childAvailableSize);

      // Force size on the flex axis
      if (direction == FlowDirection::Col) {
        c->rect.h = flexShare;
      } else {
        c->rect.w = flexShare;
      }
    } else {
      c->layout(currentChildPos, childAvailableSize);
    }

    if (direction == FlowDirection::Col) {
      float childH = c->rect.h;
      float childW = c->rect.w;

      currentChildPos.y += childH;

      this->rect.h += childH;
      this->rect.w = (std::max)(this->rect.w, childW);
    } else {
      float childH = c->rect.h;
      float childW = c->rect.w;

      currentChildPos.x += childW;

      this->rect.w += childW;
      this->rect.h = (std::max)(this->rect.h, childH);
    }
  }
}
