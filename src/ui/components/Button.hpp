#pragma once

#include "UIComponent.hpp"
#include "ui/UIEvent.hpp"

#include <optional>
#include <string_view>

class Button : public UIComponent {
public:
    enum class State {
        Common,
        Hovered,
        Pressed
    };

    Button(
        UIWindow& window,
        std::string newName,
        sf::Vector2f newPosition = { 0.f, 0.f },
        sf::Vector2f newSize = { 400.f, 400.f }
    );

    static std::string_view stateKey(State state);
    static std::optional<State> stateFromKey(std::string_view key);

    void setState(State state);
    State getState() const;

    void addState(State state, ComponentTextures textures);

    sf::FloatRect getBounds() const override;
    void render(sf::RenderTarget& target) const override;

protected:
    void onPointerEnter(const UIEvent& event) override;
    void onPointerLeave(const UIEvent& event) override;
    void onPointerPress(const UIEvent& event) override;
    void onPointerRelease(const UIEvent& event) override;
    void onPointerClick(const UIEvent& event) override;
    void resetState() override;

private:
    State m_state = State::Common;
};
