#pragma once

#include <optional>
#include <SFML/Window/Mouse.hpp>
#include <SFML/System/Vector2.hpp>

enum class UIEventType {
  PointerEnter,
  PointerLeave,
  PointerPress,
  PointerRelease,
  PointerClick,
  PointerMove
};

struct UIEvent {
  UIEventType type;
  std::optional<sf::Mouse::Button> button;
  sf::Vector2f mousePosition;
};
