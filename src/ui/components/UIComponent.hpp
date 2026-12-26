#pragma once

#include "SFML/Graphics.hpp"
#include <filesystem>
#include <optional>
#include <string>
#include <unordered_map>
#include <functional>

#include "ui/UIEvent.hpp"

class UIWindow;
class UIComponentFactory;
/*!
 *  @brief Class for all app's components
 */
class UIComponent {
    friend class UIComponentFactory;

protected:
    /*!
     *  @brief Textures belonging to a component state
     */
    struct ComponentTextures {
        sf::Texture templateTexture;
        sf::Texture labelTexture;
    };

public:
    
    /* Callback function for component */
    using Callback = std::function<void()>;

    UIComponent(
        UIWindow& window,
        std::string newName,
        sf::Vector2f newPosition = { 0.f, 0.f },
        sf::Vector2f newSize = { 400.f, 400.f }
    );

    virtual ~UIComponent() = default;

    /*!
     *  @brief Set callback function
     */
    void setCallback(Callback callback);

    /*!
     *  @brief Get component name
     */
    const std::string& getName() const;

    /*!
     *  @brief Get component position (top-left corner)
     */
    const sf::Vector2f& getPosition() const;

    /*!
     *  @brief Set component top-left corner
     */
    virtual void setPosition(sf::Vector2f newPosition);

    /*!
     *  @brief Get component active state
     */
    const std::string& getActiveState() const;

    /*!
     *  @brief Set component active state
     */
    virtual void setActiveState(const std::string& newState);

    virtual void setCommonState();

    /*!
     *  @brief Get component size
     */
    const sf::Vector2f& getSize() const;

    /*!
     *  @brief Set component size
     */
    virtual void setSize(sf::Vector2f newSize);

    /*!
     *  @brief Return component global bounds
     */
    virtual sf::FloatRect getBounds() const = 0;

    /*!
     *  @brief Draws component
     */
    virtual void render(sf::RenderTarget& target) const = 0;
    /*!
     *  @brief Perfom action based on interaction type
     */
    virtual void handleEvent(const UIEvent& event) = 0;

    UIWindow& getWindow();

protected:
    /*!
     *  @brief Signal of state change
     */
     void notify();

    std::unordered_map<std::string, ComponentTextures> m_textures;
    std::optional<sf::Sprite> m_templateSprite;
    std::optional<sf::Sprite> m_labelSprite;
private:
    /*!
     *  @brief Add new state and its textures
     */
    void addState(
        const std::string& newState,
        ComponentTextures textures
    );

private:
    std::string m_name;                         ///< @brief Component's name
    sf::Vector2f m_position;                    ///< @brief Component's top-left coordinate
    sf::Vector2f m_size;                        ///< @brief Component's width and height
    std::string m_activeState;                  ///< @brief Component's active state
    Callback m_callback;                        ///< @brief Component's callback function
    UIWindow& m_window;
};