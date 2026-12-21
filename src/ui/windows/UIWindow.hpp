#pragma once

#include <filesystem>
#include <string>
#include <utility>
#include <memory>
#include <stdexcept>
#include <vector>
#include <SFML/Graphics.hpp>
#include "ui/components/UIComponent.hpp"

/*!
 *  @brief Abstract base class for application UI windows.
 *
 *  UIWindow represents an individual interface window displayed inside
 *  the application's main render window. Derived classes are responsible
 *  for handling events, updating their state and rendering their contents.
 *
 *  The class also stores information about the component currently
 *  interacting with the mouse and the current mouse button state.
 */
class UIWindow {
public:
    /*!
     *  @brief Defines the dimensions of a UI window.
     */
    struct Size {
        unsigned int width;     /*!< Width of the window in pixels. */
        unsigned int height;    /*!< Height of the window in pixels. */
    };

    /*!
     *  @brief Constructs a UI window.
     *  @param name Name identifying the window.
     *  @param size Initial dimensions of the window.
     */
    UIWindow(std::string name, Size size)
        : size(size), name(std::move(name)) {}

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
     *
     *  Derived classes implement the handling of relevant events,
     *  such as mouse movement and button presses.
     */
    virtual void handleEvent(const sf::Event& event) = 0;

    /*!
     *  @brief Updates the internal state of the window.
     *
     *  Called during the application's update cycle.
     *  The implementation may update animations, component states
     *  or other time-dependent interface behavior.
     */
    virtual void update() = 0;

    /*!
     *  @brief Renders the window contents.
     *  @param target Render target used to draw the window.
     *
     *  The window does not own the render target. It receives a reference
     *  to the target managed by the application screen.
     */
    virtual void render(sf::RenderTarget& target) = 0;

    /*!
     *  @brief Returns the directory containing UI background textures.
     *  @return Reference to the shared background texture directory.
     */
    static const std::filesystem::path& getBackgroundPath() { return backgroundPath; }

    /*!
     *  @brief Returns the window name.
     *  @return Constant reference to the window name.
     */
    const std::string& getName() const { return name; }

    /*!
     *  @brief Changes the window name.
     *  @param newName New name assigned to the window.
     */
    void setName(std::string newName) { name = std::move(newName); }

    /*!
     *  @brief Returns the current window dimensions.
     *  @return Window dimensions.
     */
    Size getSize() const { return size; }

    /*!
     *  @brief Changes the window dimensions.
     *  @param newSize New window dimensions.
     */
    void setSize(Size newSize) { size = newSize; }

    /*!
     *  @brief Returns the component currently associated with mouse interaction.
     *  @return Pointer to the active component, or nullptr if there is none.
     *
     *  The active component is used to track the UI element currently
     *  receiving mouse interaction, including hover and press states.
     */
    UIComponent* getActiveComponent() const { return m_activeComponent; }

    /*!
     *  @brief Sets the component currently associated with mouse interaction.
     *  @param component Pointer to the component, or nullptr to clear it.
     *
     *  Derived windows may override this method to perform additional
     *  state updates when the active component changes.
     */
    virtual void setActiveComponent(UIComponent* component) { m_activeComponent = component; }

    /*!
     *  @brief Checks whether the mouse button is currently held.
     *  @return true if the mouse button is held; otherwise false.
     */
    bool mouseIsPressed() const { return m_isMousePressed; }

    /*!
     *  @brief Updates the mouse button state.
     *  @param isMousePressed Whether the mouse button is currently held.
     */
    void setIsMousePressed(bool isMousePressed) { m_isMousePressed = isMousePressed; }

    /*!
     *  @brief Identifies the UI component located at the given mouse position.
     *  @param mousePos Mouse position in window coordinates.
     *  @return Pointer to the component under the cursor, or nullptr if none is found.
     *
     *  Derived windows implement hit testing according to the geometry
     *  and arrangement of their own UI components.
     */
    virtual UIComponent* getEventComponent(sf::Vector2i mousePos) = 0;

    /*!
   * @brief Provides read-only access to the component container.
   *
   * The window retains ownership of all components.
   */
    const std::vector<std::unique_ptr<UIComponent>>& getComponents() const {
        return m_components;
    }

    /*!
     * @brief Adds a component to the window.
     * @param component Component whose ownership is transferred to the window.
     */
    void addComponent(std::unique_ptr<UIComponent> component) {
        if (!component) {
            throw std::invalid_argument("Cannot add a null UI component");
        }
        m_components.push_back(std::move(component));
    }

    /*!
     * @brief Removes all components owned by the window.
     */
    void clearAllComponents() {
        m_activeComponent = nullptr;
        m_isMousePressed = false;
        m_components.clear();
    }

    /*!
     * @brief Finds a component by its name.
     * @param name Component name.
     * @return Non-owning pointer to the component or nullptr.
     */
    UIComponent* findComponent(const std::string& name) {
        for (const auto& component : m_components) {
            if (component->getName() == name) {
                return component.get();
            }
        }
        return nullptr;
    }


private:
    inline static const std::filesystem::path backgroundPath = "assets/textures/backgrounds"; /*!< Shared directory for UI background textures. */
    Size size;                                              /*!< Current dimensions of the window. */
    std::string name;                                       /*!< Name identifying the window. */
    UIComponent* m_activeComponent = nullptr;               /*!< Component currently associated with mouse interaction. */
    bool m_isMousePressed = false;                          /*!< Indicates whether the mouse button is currently held. */
    std::vector<std::unique_ptr<UIComponent>> m_components; /*!< Owns all UI components belonging to this window. */
};