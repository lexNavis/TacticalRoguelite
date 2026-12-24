#pragma once

#include "UIConfig.hpp"

#include <filesystem>
#include <string>
#include <unordered_map>

class UIConfigLoader {
public:
    explicit UIConfigLoader(std::filesystem::path projectRoot);

    void load(const std::filesystem::path& screenConfigPath);

    const ScreenConfig& getScreenConfig() const;

    const WindowConfig& getWindowConfig(
        const std::string& windowName
    ) const;

private:
    std::filesystem::path m_projectRoot;

    ScreenConfig m_screenConfig;

    std::unordered_map<std::string, WindowConfig> m_windowConfigs;
};
