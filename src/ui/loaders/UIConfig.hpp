#pragma once

#include <filesystem>
#include <string>
#include <vector>
#include <SFML/System/Vector2.hpp>

struct ActionConfig {
  std::string type;
  std::string target;
};

struct ComponentConfig {
    std::string type;
    std::string name;
    sf::Vector2f position;
    sf::Vector2f size;
    std::optional<ActionConfig> action;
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