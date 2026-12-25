#pragma once

#include "UIComponent.hpp"
#include "ui/UIEvent.hpp"

/*!
 *  @brief Class for all app's buttons
 */
class Button : public UIComponent {
public:
    Button(
        UIWindow& window,
        std::string newName,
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

    virtual void handleEvent(const UIEvent& event) override;
};