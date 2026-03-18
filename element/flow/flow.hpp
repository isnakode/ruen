#pragma once
#include <concepts>
#include <type_traits>

#include "../BaseElement.hpp"

enum class FlowDirection { Col, Row };

template <typename E>
concept IElementChild =
    std::derived_from<typename std::remove_cvref_t<E>::element_type, IElement>;

struct WFlow : IElement {
  vector<unique_ptr<IElement>> children;
  FlowDirection direction;

  template <IElementChild... C>
  WFlow(FlowDirection direction, C&&... args) : direction(direction) {
    children.reserve(sizeof...(args));
    (children.push_back(std::forward<C>(args)), ...);
  }

  void draw(Renderer& engine) override;
  void layout(Offset position, Size availableSize = Size::Auto()) override;
  IElement* hitTest(Offset offset) override;
};

namespace ui {
template <IElementChild... C>
unique_ptr<WFlow> flow(FlowDirection direction, C&&... args) {
  return make_unique<WFlow>(direction, std::forward<C>(args)...);
}
template <IElementChild... C>
unique_ptr<WFlow> column(C&&... args) {
  return make_unique<WFlow>(FlowDirection::Col, std::forward<C>(args)...);
}
template <IElementChild... C>
unique_ptr<WFlow> row(C&&... args) {
  return make_unique<WFlow>(FlowDirection::Row, std::forward<C>(args)...);
}
}