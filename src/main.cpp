#include <iostream>
#include <cstdlib>

#include "ui/UIScreen.hpp"
#include "ui/windows/UIWindow.hpp"
#include "ui/loaders/UIConfigLoader.hpp"
#include "factories/UIWindowFactory.hpp"
#include "utils/PathUtils.hpp"

int main()
{
    try {
        const auto executablePath = utils::getExecutablePath();

        const auto projectRoot = utils::findProjectRoot(
            executablePath,
            "TacticalRoguelite"
        );

        UIConfigLoader configLoader(projectRoot);
        configLoader.load("assets/config/ui/screen.json");

        const ScreenConfig& config =
            configLoader.getScreenConfig();

        UIScreen screen(
          config.title,
          config.width,
          config.height,
          configLoader
        );

        auto initialWindow = UIWindowFactory::create(
            screen,
            configLoader.getWindowConfig(config.initialWindow)
        );

        screen.openWindow(std::move(initialWindow));

        screen.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}