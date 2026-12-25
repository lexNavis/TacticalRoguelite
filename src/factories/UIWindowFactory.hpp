#pragma once
#include <memory>
#include <filesystem>

class UIWindow;
class UIScreen;
struct WindowConfig;

class UIWindowFactory {

public:
    static std::unique_ptr<UIWindow> create(
        UIScreen& screen,
        const WindowConfig& config
    );
};