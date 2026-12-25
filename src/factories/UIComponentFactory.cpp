#include "UIComponentFactory.hpp"
#include "ui/loaders/UIConfig.hpp"
#include "ui/components/UIComponent.hpp"
#include "ui/components/Button.hpp"
#include "ui/windows/UIWindow.hpp"
#include "ui/UIScreen.hpp"
#include <stdexcept>
#include <stdexcept>
#include <memory>
#include <cstdio>

std::unique_ptr<UIComponent> UIComponentFactory::create(
  const ComponentConfig& config,
  const std::filesystem::path& windowRoot,
  UIWindow& window
)
{
  if (config.type == "button") {
    auto button = std::make_unique<Button>(
      window,
      config.name,
      config.position,
      config.size
    );

    if (config.action) {
      const auto& action = *config.action;

      if (action.type == "open_window") {
        button->setCallback([
          windowPtr = &window,
            target = action.target
        ]() {
            windowPtr->getScreen().openWindow(target);
          });
      }
      else {
        throw std::invalid_argument(
          "UIComponentFactory: unknown action type: " + action.type
        );
      }
    }

    const auto statesRoot =
      windowRoot / "buttons" / config.name / "export";

    for (const auto& entry :
      std::filesystem::directory_iterator(statesRoot))
    {
      if (!entry.is_directory()) {
        continue;
      }

      const std::string state =
        entry.path().filename().string();

      const auto statePath = entry.path();

      UIComponent::ComponentTextures textures;

      const auto templatePath = statePath / "template.png";
      const auto labelPath = statePath / "label.png";

      if (!textures.templateTexture.loadFromFile(templatePath)) {
        throw std::runtime_error(
          "UIComponentFactory: failed to load texture: " +
          templatePath.string()
        );
      }

      if (!textures.labelTexture.loadFromFile(labelPath)) {
        throw std::runtime_error(
          "UIComponentFactory: failed to load texture: " +
          labelPath.string()
        );
      }

      button->addState(state, std::move(textures));
    }

    button->setActiveState("common");

    return button;
  }

  throw std::invalid_argument(
    "UIComponentFactory: unknown component type: " + config.type
  );
}
