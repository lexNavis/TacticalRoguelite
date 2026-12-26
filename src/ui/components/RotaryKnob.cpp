#include "RotaryKnob.hpp"
#include <numbers>

RotaryKnob::RotaryKnob(
  UIWindow& window,
  std::string newName,
  int statesCount,
  int maxStates,
  sf::Vector2f newPosition,
  sf::Vector2f newSize
)
  : UIComponent(
    window,
    std::move(newName),
    newPosition,
    newSize
  ),
  m_currentState(0),
  m_maxStates(maxStates),
  m_statesCount(statesCount)
{
  if (statesCount <= 0) {
    throw std::invalid_argument("RotaryKnob: Invalid state count, should be more than 0\n");
  }
  if (maxStates <= 0) {
    throw std::invalid_argument("RotaryKnob: Invalid maxStates, should be more than 0\n");
  }
  if (statesCount > maxStates) {
    throw std::invalid_argument("RotaryKnob: Invalid state count, should be less than maxStates\n");
  }

  m_radiansPerState = sf::radians(2.f * std::numbers::pi_v<float> / m_maxStates);
}

sf::FloatRect RotaryKnob::getBounds() const
{
  if (!m_templateSprite) {
    throw std::logic_error(
      "RotaryKnob '" + getName() + "' has no active state"
    );
  }

  return m_templateSprite->getGlobalBounds();
}

void RotaryKnob::render(sf::RenderTarget& target) const
{
  if (!m_templateSprite) {
    throw std::logic_error(
      "RotaryKnob '" + getName() + "' has no active state"
    );
  }

  target.draw(*m_templateSprite);

  if (m_labelSprite) {
    target.draw(*m_labelSprite);
  }
}

void RotaryKnob::handleEvent(const UIEvent& event)
{
  /* Here we handle mouse clicks: 
   * - Left-click - move back
   * - Right-click - move forward */
  switch (event.type) {
  case UIEventType::PointerClick: {
    if (event.button.has_value()) {
      if (event.button == sf::Mouse::Button::Left) {
        switchToPreviousState();
      }
      else if (event.button == sf::Mouse::Button::Right) {
        switchToNextState();
      }
    }

    break;
  }
  default: {
    break;
  }
  }
}

void RotaryKnob::setSpriteOrigins()
{
  if (m_templateSprite) {
    const sf::Vector2f center{
      m_templateSprite->getLocalBounds().size.x / 2.f,
      m_templateSprite->getLocalBounds().size.y / 2.f
    };

    m_templateSprite->setOrigin(center);
  }

  if (m_labelSprite) {
    const sf::Vector2f center{
      m_labelSprite->getLocalBounds().size.x / 2.f,
      m_labelSprite->getLocalBounds().size.y / 2.f
    };

    m_labelSprite->setOrigin(center);
  }
}

void RotaryKnob::setCommonState()
{
  /* Preserve the currently selected state. */
}

void RotaryKnob::setActiveState(const std::string& newState)
{
  UIComponent::setActiveState(newState);
  setSpriteOrigins();

  const sf::Angle rotation =
    m_radiansPerState * static_cast<float>(m_currentState);

  if (m_templateSprite) {
    m_templateSprite->setRotation(rotation);
  }
}

void RotaryKnob::switchToNextState()
{
  if (m_currentState < m_statesCount - 1) {
    ++m_currentState;

    setActiveState(std::to_string(m_currentState));
  }
}

void RotaryKnob::switchToPreviousState()
{
  if (m_currentState > 0) {
    --m_currentState;

    setActiveState(std::to_string(m_currentState));
  }
}
