#include "Button.hpp"

#include <array>
#include <stdexcept>
#include <utility>

namespace {

constexpr std::array<std::pair<std::string_view, Button::State>, 3> kStateKeys{{
    { "common", Button::State::Common },
    { "hovered", Button::State::Hovered },
    { "pressed", Button::State::Pressed }
}};

} // namespace

std::string_view Button::stateKey(State state)
{
    for (const auto& [key, value] : kStateKeys) {
        if (value == state) {
            return key;
        }
    }
    return {};
}

std::optional<Button::State> Button::stateFromKey(std::string_view key)
{
    for (const auto& [name, value] : kStateKeys) {
        if (name == key) {
            return value;
        }
    }
    return std::nullopt;
}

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

void Button::setState(State state)
{
    m_state = state;
    applyStateTextures(std::string(stateKey(state)));
}

Button::State Button::getState() const
{
    return m_state;
}

void Button::addState(State state, ComponentTextures textures)
{
    UIComponent::addState(std::string(stateKey(state)), std::move(textures));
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
  if (!m_templateSprite) {
    throw std::logic_error(
      "Button '" + getName() + "' has no active state"
    );
  }

  target.draw(*m_templateSprite);

  if (m_labelSprite) {
    target.draw(*m_labelSprite);
  }
}

void Button::onPointerEnter(const UIEvent&)
{
    setState(State::Hovered);
}

void Button::onPointerLeave(const UIEvent&)
{
    setState(State::Common);
}

void Button::onPointerPress(const UIEvent&)
{
    setState(State::Pressed);
}

void Button::onPointerRelease(const UIEvent&)
{
    setState(State::Hovered);
}

void Button::onPointerClick(const UIEvent&)
{
    notify();
}

void Button::resetState()
{
    setState(State::Common);
}
