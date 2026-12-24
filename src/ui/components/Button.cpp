#include "Button.hpp"

Button::Button(
    std::string newName,
    sf::Vector2f newPosition,
    sf::Vector2f newSize
)
    : UIComponent(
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
