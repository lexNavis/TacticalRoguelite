
#include "UIComponent.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

UIComponent::UIComponent(
    std::string newName,
    std::filesystem::path templatePath,
    std::filesystem::path labelPath,
    sf::Vector2f newPosition,
    sf::Vector2f newSize
)
    : m_templatePath(std::move(templatePath)),
    m_labelPath(std::move(labelPath)),
    m_name(std::move(newName))
{
    addState("Common");
    addState("Hovered");
    addState("Pressed");
    /* Set default state */
    setActiveState("Common");

    setSize(newSize);
    setPosition(newPosition);
}

const std::filesystem::path& UIComponent::getTemplatePath() const
{
    return m_templatePath;
}

const std::filesystem::path& UIComponent::getLabelPath() const
{
    return m_labelPath;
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
}

const std::string& UIComponent::getActiveState() const
{
    return m_activeState;
}

void UIComponent::setActiveState(const std::string& newState)
{
    const auto it = std::find(
        m_states.begin(),
        m_states.end(),
        newState
    );

    if (it == m_states.end()) {
        throw std::invalid_argument(
            "UIComponent: attempt to activate an unregistered state: " + newState
        );
    }

    m_activeState = newState;
}

const sf::Vector2f& UIComponent::getSize() const
{
    return m_size;
}

void UIComponent::setSize(sf::Vector2f newSize)
{
    m_size = newSize;
}

void UIComponent::addState(const std::string& newState)
{
    const auto it = std::find(
        m_states.begin(),
        m_states.end(),
        newState
    );

    if (it != m_states.end()) {
        return;
    }

    m_states.push_back(newState);
}
