#include "MainMenuWindow.hpp"

#include <filesystem>
#include <stdexcept>

MainMenuWindow::MainMenuWindow(std::string name, Size size)
    : UIWindow(name, size),
    sprite(texture),
    trainingButton(
        "training",
        "assets/textures/buttons/main_menu/export/templates",
        "assets/textures/buttons/main_menu/export/labels/training",
        { 708.f, 317.f }
    ),
    newGameButton(
        "newgame",
        "assets/textures/buttons/main_menu/export/templates",
        "assets/textures/buttons/main_menu/export/labels/newgame",
        { 708.f, 487.f }
    ),
    settingsButton(
        "settings",
        "assets/textures/buttons/main_menu/export/templates",
        "assets/textures/buttons/main_menu/export/labels/settings",
        { 708.f, 657.f }
    ),
    exitButton(
        "exit",
        "assets/textures/buttons/main_menu/export/templates",
        "assets/textures/buttons/main_menu/export/labels/exit",
        { 708.f, 827.f }
    )
{
    const std::filesystem::path path =
        "assets/textures/backgrounds/main_menu/export/main_menu.png";

    /*
     * Load the background texture.
     * Abort initialization if the resource is unavailable.
     */
    if (!texture.loadFromFile(path))
    {
        throw std::runtime_error(
            "Failed to load texture: " + path.string()
        );
    }

    /*
     * Synchronize the sprite with the loaded texture dimensions.
     * The resetRect argument updates the texture rectangle.
     */
    sprite.setTexture(texture, true);
}

void MainMenuWindow::handleEvent(const sf::Event& event)
{
    /* Handle the beginning of a mouse click. */
    if (event.is<sf::Event::MouseButtonPressed>())
    {
        if (const auto* mouseEvent = event.getIf<sf::Event::MouseButtonPressed>())
        {
            /*
             * Only the left mouse button is used for menu interaction.
             * Other mouse buttons are ignored.
             */
            if (mouseEvent->button != sf::Mouse::Button::Left) {
                return;
            }

            setIsMousePressed(true);

            /* Identify the component located under the cursor. */
            UIComponent* activeComponent = getEventComponent(mouseEvent->position);
            setActiveComponent(activeComponent);

            /*
             * Apply the pressed state if the cursor is over a component.
             * Clicking outside the buttons does not activate any component.
             */
            if (activeComponent) {
                activeComponent->setActiveState("Pressed");
            }
        }
    }

    /* Handle the end of a mouse click. */
    else if (event.is<sf::Event::MouseButtonReleased>())
    {
        if (const auto* mouseEvent = event.getIf<sf::Event::MouseButtonReleased>())
        {
            if (mouseEvent->button != sf::Mouse::Button::Left) {
                return;
            }

            /*
             * Find the component under the cursor at the release position.
             * Compare it with the component that was active when the mouse
             * button was pressed.
             */
            UIComponent* activeComponent = getEventComponent(mouseEvent->position);

            if (activeComponent) {
                if (activeComponent == getActiveComponent()) {
                    /*
                     * The cursor is still over the original component.
                     * Keep its pressed visual state.
                     */
                    activeComponent->setActiveState("Hovered");
                }
                else {
                    /*
                     * The cursor was moved to another component before release.
                     * Reset the previous component and hover the new one.
                     */
                    setActiveComponent(activeComponent);
                    activeComponent->setActiveState("Hovered");
                }
            }
            else {
                /*
                 * The cursor was released outside all components.
                 * Clear the active component.
                 */
                setActiveComponent(activeComponent);
            }

            /* Finish the current mouse interaction. */
            setIsMousePressed(false);
        }
    }

    /* Handle mouse movement. */
    else if (event.is<sf::Event::MouseMoved>())
    {
        if (const auto* mouseEvent = event.getIf<sf::Event::MouseMoved>())
        {
            /*
             * While the mouse button is held, the active component remains unchanged.
             * This prevents other components from receiving the hover state during a drag.
             */
            if (mouseIsPressed()) {
                return;
            }

            /* Identify the component currently located under the cursor. */
            UIComponent* activeComponent = getEventComponent(mouseEvent->position);

            /*
             * Switch the active component.
             * The previous component is reset to its default state
             * inside setActiveComponent().
             */
            setActiveComponent(activeComponent);

            /* Apply the hover state if the cursor is over a component. */
            if (activeComponent) {
                activeComponent->setActiveState("Hovered");
            }
        }
    }
}

void MainMenuWindow::update()
{
    /*
     * Reserved for menu animations and other time-dependent updates.
     * No additional update logic is currently required.
     */
}

void MainMenuWindow::render(sf::RenderTarget& target)
{
    /*
     * Draw the background before the buttons.
     * This ensures that all menu components appear above it.
     */
    target.draw(sprite);

    trainingButton.render(target);
    newGameButton.render(target);
    settingsButton.render(target);
    exitButton.render(target);
}

void MainMenuWindow::setActiveComponent(UIComponent* component)
{
    UIComponent* old = getActiveComponent();

    /*
     * Avoid unnecessary state changes if the requested component
     * is already active.
     */
    if (old == component)
        return;

    /*
     * Reset the previous component before assigning the new one.
     * This prevents multiple components from retaining an active visual state.
     */
    if (old)
        old->setActiveState("Common");

    UIWindow::setActiveComponent(component);
}

UIComponent* MainMenuWindow::getEventComponent(sf::Vector2i mousePos)
{
    /*
     * Convert integer mouse coordinates to floating-point coordinates
     * expected by sf::FloatRect::contains().
     */
    sf::Vector2f mousePosf(mousePos.x, mousePos.y);

    /*
     * Check each menu button and return the first component
     * whose bounds contain the cursor position.
     */
    if (trainingButton.getBounds().contains(mousePosf)) {
        return &trainingButton;
    }
    else if (newGameButton.getBounds().contains(mousePosf)) {
        return &newGameButton;
    }
    else if (settingsButton.getBounds().contains(mousePosf)) {
        return &settingsButton;
    }
    else if (exitButton.getBounds().contains(mousePosf)) {
        return &exitButton;
    }

    /* No interactive component was found at the specified position. */
    return nullptr;
}