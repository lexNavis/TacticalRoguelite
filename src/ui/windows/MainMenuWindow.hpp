#pragma once

#include "UIWindow.hpp"
#include "ui/components/UIComponent.hpp"
#include "ui/components/Button.hpp"

/*!
 *  @brief Main menu window of the application.
 *
 *  Provides the main navigation interface and handles user interaction
 *  with the available menu buttons.
 *
 *  The window contains the background image and four buttons:
 *  Training, New Game, Settings and Exit.
 */
class MainMenuWindow : public UIWindow {
public:
    /*!
     *  @brief Constructs the main menu window.
     *  @param name Name identifying the window.
     *  @param size Initial dimensions of the window.
     */
    MainMenuWindow(std::string name, Size size);

    /*!
     *  @brief Virtual destructor.
     */
    virtual ~MainMenuWindow() = default;

    /*!
     *  @brief Processes input events directed to the main menu.
     *  @param event Event received from the application screen.
     *
     *  Handles mouse movement, button presses and releases.
     *  Determines which menu component is involved in the interaction
     *  and updates its visual state accordingly.
     */
    void handleEvent(const sf::Event& event) override;

    /*!
     *  @brief Updates the main menu state.
     *
     *  Called during the application update cycle.
     *  Can be used for updating menu animations and other
     *  time-dependent visual effects.
     */
    void update() override;

    /*!
     *  @brief Renders the main menu.
     *  @param target Render target used to draw the menu.
     *
     *  Draws the background and all menu components.
     */
    void render(sf::RenderTarget& target) override;

    /*!
     *  @brief Changes the component currently associated with mouse interaction.
     *  @param component Pointer to the new active component, or nullptr.
     *
     *  Resets the previous component to its default state before
     *  assigning the new one.
     */
    void setActiveComponent(UIComponent* component) override;

    /*!
     *  @brief Finds the UI component located at the given mouse position.
     *  @param mousePos Mouse position in window coordinates.
     *  @return Pointer to the component under the cursor, or nullptr if none is found.
     *
     *  Checks the bounds of the main menu buttons to determine
     *  which component should receive mouse interaction.
     */
    UIComponent* getEventComponent(sf::Vector2i mousePos) override;

private:
    inline static const std::filesystem::path localPath = "main_menu/export/main_menu.png"; /*!< Relative path to the main menu background texture. */

    sf::Texture texture;             /*!< Background texture. */
    sf::Sprite  sprite;              /*!< Sprite used to display the background. */

    Button trainingButton;           /*!< Opens the training mode. */
    Button newGameButton;            /*!< Entry point for the future full game mode. */
    Button settingsButton;           /*!< Opens the settings window. */
    Button exitButton;               /*!< Initiates the application exit process. */
};