#pragma once

#include "SFML/Graphics.hpp"
#include <filesystem>
#include <string>
#include <vector>

/*!
 *  @brief Class for all app's components
 */
class UIComponent {
public:

    UIComponent(
        std::string newName,
        std::filesystem::path templatePath,
        std::filesystem::path labelPath,
        sf::Vector2f newPosition = { 0.f, 0.f },
        sf::Vector2f newSize = { 400.f, 400.f }
    );

    virtual ~UIComponent() = default;

    /*!
     *  @brief Get folder with template textures
     */
    const std::filesystem::path& getTemplatePath() const;

    /*!
     *  @brief Get folder with labels textures
     */
    const std::filesystem::path& getLabelPath() const;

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

protected:
    /*!
     *  @brief Add new state
     */
    void addState(const std::string& newState);
private:
	std::filesystem::path m_templatePath;						///< @brief Relative path to component's template folder
	std::filesystem::path m_labelPath;							///< @brief Relative path to component's text folder
	std::string		m_name;										///< @brief Component's name
	sf::Vector2f	m_position;									///< @brief Component's top-left coordinate
	sf::Vector2f	m_size;										///< @brief Component's width and height
	std::vector <std::string> m_states;							///< @brief All component's states
	std::string		m_activeState;								///< @brief Component's active state
};