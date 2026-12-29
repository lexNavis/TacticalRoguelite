#include "Widget.hpp"

Widget::Widget(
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

sf::FloatRect Widget::getBounds() const
{
  if (!m_templateSprite) {
    throw std::logic_error(
      "Widget '" + getName() + "' has no active state"
    );
  }

  return m_templateSprite->getGlobalBounds();
}

void Widget::render(sf::RenderTarget& target) const
{
  if (!m_templateSprite) {
    throw std::logic_error(
      "Widget '" + getName() + "' has no active state"
    );
  }

  target.draw(*m_templateSprite);

  if (m_labelSprite) {
    target.draw(*m_labelSprite);
  }
}
