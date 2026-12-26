#pragma once

#include "UIComponent.hpp"
#include "ui/UIEvent.hpp"

#include <functional>

class RotaryKnob : public UIComponent {
public:
  using StateChangedCallback = std::function<void(int)>;

  RotaryKnob(
    UIWindow& window,
    std::string newName,
    int statesCount,
    int maxStates,
    sf::Vector2f newPosition = { 0.f, 0.f },
    sf::Vector2f newSize = { 400.f, 400.f }
  );

  /*!
   *  @brief Return button global bounds
   */
  sf::FloatRect getBounds() const override;

  /*!
   *  @brief Draws button
   */
  void render(sf::RenderTarget& target) const override;

  int getState() const;
  void setState(int state);

  void setStateChangedCallback(StateChangedCallback callback);

  void addState(int state, ComponentTextures textures);

  void setSpriteOrigins();

protected:
  void onPointerClick(const UIEvent& event) override;

private:
  /*!
   *  @brief Switch knob state to next, if it is possible
   */
  void switchToNextState();
  /*!
   *  @brief Switch knob state to previous, if it is possible
   */
  void switchToPreviousState();

private:
  int m_currentState = 0;             /*!< @brief Current knob state */
  int m_maxStates = 0;                /*!< @brief Max knob states possible. Used for appropriate rendering */
  int m_statesCount = 0;              /*!< @brief Real knob states count */
  sf::Angle m_radiansPerState;        /*!< @brief How many radians should we rotate knob to switch state */
  StateChangedCallback m_stateChangedCallback;
};
