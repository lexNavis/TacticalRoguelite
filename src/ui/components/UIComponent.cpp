#include "UIComponent.hpp"

#include <stdexcept>
#include <utility>

UIComponent::UIComponent(
  UIWindow& window,
  std::string newName,
  sf::Vector2f newPosition,
  sf::Vector2f newSize
)
  : m_window(window),
  m_name(std::move(newName)),
  m_position(newPosition),
  m_size(newSize)
{
}

void UIComponent::setCallback(Callback callback)
{
  m_callback = std::move(callback);
}

const std::string& UIComponent::getName() const
{
  return m_name;
}

const sf::Vector2f& UIComponent::getPosition() const
{
  return m_position;
}

void UIComponent::setPosition(sf::Vector2f newPosition)
{
  m_position = newPosition;

  if (m_templateSprite) {
    m_templateSprite->setPosition(m_position);
  }

  if (m_labelSprite) {
    m_labelSprite->setPosition(m_position);
  }
}

const sf::Vector2f& UIComponent::getSize() const
{
  return m_size;
}

void UIComponent::setSize(sf::Vector2f newSize)
{
  m_size = newSize;

  if (m_templateSprite) {
    const sf::Vector2u textureSize =
      m_templateSprite->getTexture().getSize();

    m_templateSprite->setScale({
        m_size.x / static_cast<float>(textureSize.x),
        m_size.y / static_cast<float>(textureSize.y)
      });
  }

  if (m_labelSprite) {
    const sf::Vector2u textureSize =
      m_labelSprite->getTexture().getSize();

    m_labelSprite->setScale({
        m_size.x / static_cast<float>(textureSize.x),
        m_size.y / static_cast<float>(textureSize.y)
      });
  }
}

sf::FloatRect UIComponent::getBounds() const
{
  if (!m_templateSprite) {
    throw std::logic_error(
      "UIComponent '" + getName() + "' has no active state"
    );
  }

  return m_templateSprite->getGlobalBounds();
}

void UIComponent::setState(const std::string& state)
{
  applyStateTextures(state);
  m_activeState = state;
}

const std::string& UIComponent::getState() const
{
  return m_activeState;
}

void UIComponent::render(sf::RenderTarget& target) const
{
  if (!m_templateSprite) {
    throw std::logic_error(
      "UIComponent '" + getName() + "' has no active state"
    );
  }

  target.draw(*m_templateSprite);

  if (m_labelSprite) {
    target.draw(*m_labelSprite);
  }
}

void UIComponent::handleEvent(const UIEvent& event)
{
  switch (event.type) {
  case UIEventType::PointerEnter: {
    onPointerEnter(event);
    break;
  }
  case UIEventType::PointerLeave: {
    onPointerLeave(event);
    break;
  }
  case UIEventType::PointerPress: {
    onPointerPress(event);
    break;
  }
  case UIEventType::PointerRelease: {
    onPointerRelease(event);
    break;
  }
  case UIEventType::PointerClick: {
    onPointerClick(event);
    break;
  }
  case UIEventType::PointerMove: {
    onPointerMove(event);
    break;
  }
  }
}

UIWindow& UIComponent::getWindow()
{
  return m_window;
}

void UIComponent::notify()
{
  if (m_callback) {
    m_callback();
  }
}

void UIComponent::addState(
  const std::string& state,
  ComponentTextures textures
)
{
  const auto [it, inserted] = m_textures.emplace(
    state,
    std::move(textures)
  );

  if (!inserted) {
    throw std::invalid_argument(
      "UIComponent: duplicate state: " + state
    );
  }
}

void UIComponent::applyStateTextures(const std::string& state)
{
  const auto it = m_textures.find(state);

  if (it == m_textures.end()) {
    throw std::invalid_argument(
      "UIComponent: attempt to activate an unregistered state: " + state
    );
  }

  m_templateSprite.emplace(it->second.templateTexture);

  if (
    it->second.labelTexture.getSize().x > 0 &&
    it->second.labelTexture.getSize().y > 0
    ) {
    m_labelSprite.emplace(it->second.labelTexture);
  }
  else {
    m_labelSprite.reset();
  }

  setPosition(m_position);
  setSize(m_size);
}
