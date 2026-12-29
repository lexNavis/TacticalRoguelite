
#pragma once
#include <vector>
#include "UIComponent.hpp"
#include "ui/UIEvent.hpp"

class RotaryKnob : public UIComponent {
public:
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

  /*!
   *  @brief Return current state identifier
   */
  const std::string& getState() const;

  /*!
   *  @brief Set current state by its identifier
   */
  void setState(const std::string& state);

  /*!
   *  @brief Add a state with its textures
   */
  void addState(
    const std::string& state,
    ComponentTextures textures
  );

  void setSpriteOrigins();

protected:
  void onPointerClick(const UIEvent& event) override;

private:
  /*!
   *  @brief Set state by its internal numeric index
   */
  void setState(int state);

  /*!
   *  @brief Switch knob state to next, if it is possible
   */
  void switchToNextState();

  /*!
   *  @brief Switch knob state to previous, if it is possible
   */
  void switchToPreviousState();

private:
  int m_currentState = 0;
  int m_maxStates = 0;
  int m_statesCount = 0;
  sf::Angle m_radiansPerState;
  std::vector<std::string> m_stateNames;
};
