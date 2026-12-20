#include "MainMenuWindow.hpp"
#include <string>
#include <iostream>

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

    if (!texture.loadFromFile(path))
    {
        throw std::runtime_error(
            "Failed to load texture: " + path.string()
        );
    }

    sprite.setTexture(texture, true);
}

void MainMenuWindow::handleEvent(const sf::Event& event)
{

}
void MainMenuWindow::update() {

}
void MainMenuWindow::render(sf::RenderTarget& target)
{

	target.draw(sprite);
	trainingButton.render(target);
	newGameButton.render(target);
	settingsButton.render(target);
	exitButton.render(target);
}