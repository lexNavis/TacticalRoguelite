#pragma once

#include "UIComponent.hpp"
#include "ui/UIEvent.hpp"

class Button : public UIComponent {
public:
  Button(
    UIWindow& window,
    std::string newName,
    sf::Vector2f newPosition = { 0.f, 0.f },
    sf::Vector2f newSize = { 400.f, 400.f }
  );

protected:
  void onPointerEnter(const UIEvent& event) override;
  void onPointerLeave(const UIEvent& event) override;
  void onPointerPress(const UIEvent& event) override;
  void onPointerRelease(const UIEvent& event) override;
  void onPointerClick(const UIEvent& event) override;

  void resetState() override;
};
