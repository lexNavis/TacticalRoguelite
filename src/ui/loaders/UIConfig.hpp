#pragma once

#include <filesystem>
#include <string>
#include <vector>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Color.hpp>

struct ActionConfig {
  std::string type;
  std::string target;
};

struct DefaultAppearanceConfig {
  std::string label;
  sf::Color backgroundColor;
  std::filesystem::path font;
  sf::Color textColor;
  sf::Color borderColor;
  float borderThickness = 0.f;
};

struct ComponentConfig {
    std::string type;
    std::string name;
    sf::Vector2f position;
    sf::Vector2f size;
    std::optional<ActionConfig> action;
    std::optional<DefaultAppearanceConfig> defaultAppearance;
};

struct WindowConfig {
    std::string window;
    std::filesystem::path background;
    sf::Vector2f size;
    std::filesystem::path windowRoot;
    std::vector<ComponentConfig> components;
};

struct ScreenConfig {
    std::string title;
    unsigned int width;
    unsigned int height;
    std::string initialWindow;
    std::vector<std::filesystem::path> imports;
};