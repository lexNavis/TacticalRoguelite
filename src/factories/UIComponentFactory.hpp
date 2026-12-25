#pragma once
#include <memory>
#include <filesystem>
#include <SFML/System/Vector2.hpp>

class UIComponent;
class UIWindow;
struct ComponentConfig;
class Button;
struct DefaultAppearanceConfig;

class UIComponentFactory {

public:
    static std::unique_ptr<UIComponent> create(
        const ComponentConfig& config,
        const std::filesystem::path& windowRoot,
        UIWindow& window
    );
private:
  static void addDefaultState(
    Button& button,
    const DefaultAppearanceConfig& appearance,
    sf::Vector2f size
  );
};