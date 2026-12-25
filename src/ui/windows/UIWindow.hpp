#pragma once

#include <filesystem>
#include <string>
#include <utility>
#include <memory>
#include <stdexcept>
#include <vector>
#include <SFML/Graphics.hpp>
#include "ui/components/UIComponent.hpp"

class UIScreen;
/*!
 *  @brief Class for application UI windows.
 *
 *  UIWindow represents an individual interface window displayed inside
 *  the application's main render window.
 *
 *  The class also stores information about the component currently
 *  interacting with the mouse and the current mouse button state.
 */
class UIWindow {
public:

    /*!
     *  @brief Constructs a UI window.
     *  @param name Name identifying the window.
     *  @param size Initial dimensions of the window.
     */
    UIWindow(UIScreen& screen, std::string name, sf::Vector2f size);

    /*!
     *  @brief Virtual destructor.
     *
     *  Ensures that derived window objects are properly destroyed
     *  when deleted through a pointer to UIWindow.
     */
    virtual ~UIWindow() = default;

    /*!
     *  @brief Processes an input event.
     *  @param event Event received from the application window.
     *  @param screen Active screen
     *
     *  Derived classes implement the handling of relevant events,
     *  such as mouse movement and button presses.
     */
    virtual void handleEvent(
        const sf::Event& event,
        const sf::RenderWindow& screen
    );

    /*!
     *  @brief Updates the internal state of the window.
     *
     *  Called during the application's update cycle.
     *  The implementation may update animations, component states
     *  or other time-dependent interface behavior.
     */
    virtual void update();

    /*!
     *  @brief Renders the window contents.
     *  @param target Render target used to draw the window.
     *
     *  The window does not own the render target. It receives a reference
     *  to the target managed by the application screen.
     */
    virtual void render(sf::RenderTarget& target);

    /*!
     *  @brief Returns the window name.
     *  @return Constant reference to the window name.
     */
    const std::string& getName() const;

    /*!
     *  @brief Changes the window name.
     *  @param newName New name assigned to the window.
     */
    void setName(std::string newName);

    /*!
     *  @brief Returns the current window dimensions.
     *  @return Window dimensions.
     */
    sf::Vector2f getSize() const;

    /*!
     *  @brief Changes the window dimensions.
     *  @param newSize New window dimensions.
     */
    void setSize(sf::Vector2f newSize);

    /*!
     *  @brief Returns the component currently associated with mouse interaction.
     *  @return Pointer to the active component, or nullptr if there is none.
     *
     *  The active component is used to track the UI element currently
     *  receiving mouse interaction, including hover and press states.
     */
    UIComponent* getActiveComponent() const;

    /*!
     *  @brief Sets the component currently associated with mouse interaction.
     *  @param component Pointer to the component, or nullptr to clear it.
     */
    virtual void setActiveComponent(UIComponent* component);

    /*!
     *  @brief Checks whether the mouse button is currently held.
     *  @return true if the mouse button is held; otherwise false.
     */
    bool mouseIsPressed() const;

    /*!
     *  @brief Updates the mouse button state.
     *  @param isMousePressed Whether the mouse button is currently held.
     */
    void setIsMousePressed(bool isMousePressed);

    /*!
     *  @brief Identifies the UI component located at the given mouse position.
     *  @param mousePos Mouse position in window coordinates.
     *  @return Pointer to the component under the cursor, or nullptr if none is found.
     */
    virtual UIComponent* getEventComponent(sf::Vector2f mousePos);

    /*!
     * @brief Provides read-only access to the component container.
     *
     * The window retains ownership of all components.
     */
    const std::vector<std::unique_ptr<UIComponent>>& getComponents() const;

    /*!
     * @brief Adds a component to the window.
     * @param component Component whose ownership is transferred to the window.
     */
    void addComponent(std::unique_ptr<UIComponent> component);

    /*!
     * @brief Removes all components owned by the window.
     */
    void clearAllComponents();

    /*!
     * @brief Finds a component by its name.
     * @param name Component name.
     * @return Non-owning pointer to the component or nullptr.
     */
    UIComponent* findComponent(const std::string& name);
    /*!
     * @brief Loads background image
     * @param path Path to image
     */
    void loadBackground(const std::filesystem::path& path);

    UIScreen& getScreen();

protected:
    sf::Texture m_backgroundTexture;
    std::optional<sf::Sprite> m_backgroundSprite;

private:
    sf::Vector2f m_size;                                    /*!< Current dimensions of the window. */
    std::string m_name;                                     /*!< Name identifying the window. */
    UIComponent* m_activeComponent = nullptr;               /*!< Component currently associated with mouse interaction. */
    bool m_isMousePressed = false;                          /*!< Indicates whether the mouse button is currently held. */
    std::vector<std::unique_ptr<UIComponent>> m_components; /*!< Owns all UI components belonging to this window. */
    UIScreen& m_screen;
};