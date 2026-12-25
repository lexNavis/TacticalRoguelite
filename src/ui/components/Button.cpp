#include "Button.hpp"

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

sf::FloatRect Button::getBounds() const
{
    if (!m_templateSprite) {
        throw std::logic_error(
            "Button '" + getName() + "' has no active state"
        );
    }

    return m_templateSprite->getGlobalBounds();
}

void Button::render(sf::RenderTarget& target) const
{
    if (!m_templateSprite || !m_labelSprite) {
        throw std::logic_error(
            "Button '" + getName() + "' has no active state"
        );
    }

    target.draw(*m_templateSprite);
    target.draw(*m_labelSprite);
}

void Button::handleEvent(const UIEvent& event)
{
  switch (event.type) {
  case UIEventType::PointerEnter: {
    setActiveState("hovered");
    break;
  }
  case UIEventType::PointerLeave: {
    setActiveState("common");
    break;
  }
  case UIEventType::PointerPress: {
    setActiveState("pressed");
    break;
  }
  case UIEventType::PointerRelease: {
    setActiveState("hovered");
    break;
  }
  case UIEventType::PointerClick: {
    notify();
    break;
  }
  default: {
    break;
  }
  }
}
