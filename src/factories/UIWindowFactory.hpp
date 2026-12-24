#pragma once
#include <memory>
#include <filesystem>

class UIWindow;
struct WindowConfig;

class UIWindowFactory {

public:
    static std::unique_ptr<UIWindow> create(
        const WindowConfig& config
    );
};