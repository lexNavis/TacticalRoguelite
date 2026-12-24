#include "UIWindowFactory.hpp"
#include "UIComponentFactory.hpp"
#include "ui/loaders/UIConfig.hpp"
#include "ui/windows/UIWindow.hpp"
#include <stdexcept>
#include <memory>

std::unique_ptr<UIWindow> UIWindowFactory::create(
  const WindowConfig& config
)
{
  auto window = std::make_unique<UIWindow>(
    config.window,
    config.size
  );

  window->loadBackground(config.windowRoot / config.background);

  for (const ComponentConfig& component : config.components) {
    window->addComponent(
      UIComponentFactory::create(component, config.windowRoot)
    );
  }

  return window;
}