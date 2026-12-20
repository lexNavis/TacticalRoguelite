#pragma once
#include "UIWindow.hpp"
#include "ui/components/Button.hpp"

class MainMenuWindow : public UIWindow {
public:
    MainMenuWindow(std::string name, Size size); 
    virtual ~MainMenuWindow() = default;
    void handleEvent(const sf::Event& event) override;
    void update() override;
    void render(sf::RenderTarget& target) override;

private:
    inline static const std::filesystem::path localPath = "main_menu/export/main_menu.png";
    sf::Texture texture;    
    sf::Sprite  sprite;
    Button trainingButton;
    Button newGameButton;
    Button settingsButton;
    Button exitButton;
};