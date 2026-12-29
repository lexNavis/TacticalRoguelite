
#include "RotaryKnob.hpp"
#include <algorithm>
#include <numbers>
#include <stdexcept>
#include <string>
#include <utility>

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
    throw std::invalid_argument(
      "RotaryKnob: Invalid state count, should be more than 0"
    );
  }

  if (maxStates <= 0) {
    throw std::invalid_argument(
      "RotaryKnob: Invalid maxStates, should be more than 0"
    );
  }

  if (statesCount > maxStates) {
    throw std::invalid_argument(
      "RotaryKnob: Invalid state count, should be less than maxStates"
    );
  }

  m_radiansPerState = sf::radians(
    2.f * std::numbers::pi_v<float> /
    static_cast<float>(m_maxStates)
  );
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

void RotaryKnob::onPointerClick(const UIEvent& event)
{
  /* Left-click moves back, right-click moves forward. */
  if (!event.button.has_value()) {
    return;
  }

  if (event.button == sf::Mouse::Button::Left) {
    switchToPreviousState();
  }
  else if (event.button == sf::Mouse::Button::Right) {
    switchToNextState();
  }
}

const std::string& RotaryKnob::getState() const
{
  return UIComponent::getState();
}

void RotaryKnob::setState(const std::string& state)
{
  const auto it = std::find(
    m_stateNames.begin(),
    m_stateNames.end(),
    state
  );

  if (it == m_stateNames.end()) {
    throw std::invalid_argument(
      "RotaryKnob '" + getName() +
      "': unknown state: " + state
    );
  }

  const int index = static_cast<int>(
    std::distance(m_stateNames.begin(), it)
    );

  setState(index);
}

void RotaryKnob::setState(int state)
{
  if (state < 0 || state >= static_cast<int>(m_stateNames.size())) {
    throw std::out_of_range(
      "RotaryKnob '" + getName() +
      "': state index out of range: " + std::to_string(state)
    );
  }

  const bool changed = (state != m_currentState);

  UIComponent::setState(m_stateNames[state]);

  m_currentState = state;

  setSpriteOrigins();

  const sf::Angle rotation =
    m_radiansPerState * static_cast<float>(m_currentState);

  if (m_templateSprite) {
    m_templateSprite->setRotation(rotation);
  }

  if (changed) {
    notify();
  }
}

void RotaryKnob::addState(
  const std::string& state,
  ComponentTextures textures
)
{
  if (m_stateNames.size() >= static_cast<std::size_t>(m_statesCount)) {
    throw std::runtime_error(
      "RotaryKnob '" + getName() + "': too many states registered"
    );
  }

  UIComponent::addState(state, std::move(textures));
  m_stateNames.push_back(state);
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

void RotaryKnob::switchToNextState()
{
  if (m_currentState < m_statesCount - 1) {
    setState(m_currentState + 1);
  }
}

void RotaryKnob::switchToPreviousState()
{
  if (m_currentState > 0) {
    setState(m_currentState - 1);
  }
}
