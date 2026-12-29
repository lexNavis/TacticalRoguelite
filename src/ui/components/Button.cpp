#include "Button.hpp"

#include <utility>

Button::Button(
  UIWindow& window,
  std::string newName,
  sf::Vector2f newPosition,
  sf::Vector2f newSize
)
  : UIComponent(
    window,
    std::move(newName),
    newPosition,
    newSize
  )
{
}

void Button::onPointerEnter(const UIEvent&)
{
  setState("hovered");
}

void Button::onPointerLeave(const UIEvent&)
{
  setState("common");
}

void Button::onPointerPress(const UIEvent&)
{
  setState("pressed");
}

void Button::onPointerRelease(const UIEvent&)
{
  setState("hovered");
}

void Button::onPointerClick(const UIEvent&)
{
  notify();
}

void Button::resetState()
{
  setState("common");
}
