#pragma once
#include <memory>
#include <filesystem>

class UIComponent;
class UIWindow;
struct ComponentConfig;

class UIComponentFactory {

public:
    static std::unique_ptr<UIComponent> create(
        const ComponentConfig& config,
        const std::filesystem::path& windowRoot,
        UIWindow& window
    );
};