#include "UIWindowFactory.hpp"
#include "UIComponentFactory.hpp"
#include "ui/loaders/UIConfig.hpp"
#include "ui/windows/UIWindow.hpp"
#include "ui/UIScreen.hpp"
#include <stdexcept>
#include <memory>

std::unique_ptr<UIWindow> UIWindowFactory::create(
  UIScreen& screen,
  const WindowConfig& config
)
{
  auto window = std::make_unique<UIWindow>(
    screen,
    config.window,
    config.size
  );

  window->loadBackground(config.windowRoot / config.background);

  for (const ComponentConfig& component : config.components) {
    window->addComponent(
      UIComponentFactory::create(
        component,
        config.windowRoot,
        *window
      )
    );
  }

  return window;
}