
#include "UIComponentFactory.hpp"
#include "ui/loaders/UIConfig.hpp"
#include "ui/components/UIComponent.hpp"
#include "ui/components/Button.hpp"
#include "ui/windows/UIWindow.hpp"
#include "ui/UIScreen.hpp"

#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>

#include <stdexcept>
#include <memory>
#include <filesystem>
#include <string>
#include <utility>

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

    /*
     * Configure the button callback if an action is specified.
     */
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
      else if (action.type == "close_window") {
        button->setCallback([
          windowPtr = &window
        ]() {
            windowPtr->getScreen().closeActiveWindow();
          });
      }
      else if (action.type == "exit") {
        button->setCallback([
          windowPtr = &window
        ]() {
            windowPtr->getScreen().requestExit();
          });
      }
      else {
        throw std::invalid_argument(
          "UIComponentFactory: unknown action type: " +
          action.type
        );
      }
    }

    /*
     * Select the texture creation method:
     * generate textures from the default configuration
     * or load existing texture files.
     */
    if (config.defaultAppearance) {
      addDefaultState(*button, *config.defaultAppearance, config.size);
    }
    else {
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

        const auto& statePath = entry.path();

        UIComponent::ComponentTextures textures;

        const auto templatePath = statePath / "template.png";
        const auto labelPath = statePath / "label.png";

        if (!textures.templateTexture.loadFromFile(templatePath)) {
          throw std::runtime_error(
            "UIComponentFactory: failed to load texture: " +
            templatePath.string()
          );
        }

        if (std::filesystem::exists(labelPath)) {
          if (!textures.labelTexture.loadFromFile(labelPath)) {
            throw std::runtime_error(
              "UIComponentFactory: failed to load texture: " +
              labelPath.string()
            );
          }
        }

        button->addState(state, std::move(textures));
      }
    }

    button->setActiveState("common");

    return button;
  }

  throw std::invalid_argument(
    "UIComponentFactory: unknown component type: " + config.type
  );

}

  void UIComponentFactory::addDefaultState(
    Button& button,
    const DefaultAppearanceConfig& appearance,
    sf::Vector2f size
  )
  {
    UIComponent::ComponentTextures textures;

    constexpr unsigned int resolutionScale = 4;

    const sf::Vector2u textureSize{
        static_cast<unsigned int>(size.x * resolutionScale),
        static_cast<unsigned int>(size.y * resolutionScale)
    };

    sf::RenderTexture renderTexture;
    if (!renderTexture.resize(textureSize)) {
      throw std::runtime_error(
        "UIComponentFactory: failed to create default button texture"
      );
    }

    /*
     * Create the button background and border.
     */
    sf::RectangleShape background{
        sf::Vector2f{
            static_cast<float>(textureSize.x),
            static_cast<float>(textureSize.y)
        }
    };

    background.setFillColor(appearance.backgroundColor);
    background.setOutlineColor(appearance.borderColor);
    background.setOutlineThickness(
      appearance.borderThickness * resolutionScale
    );

    renderTexture.clear(sf::Color::Transparent);
    renderTexture.draw(background);

    /*
     * Load the font and create the button label.
     */
    sf::Font font;
    if (!font.openFromFile(appearance.font)) {
      throw std::runtime_error(
        "UIComponentFactory: failed to load font: " +
        appearance.font.string()
      );
    }

    sf::Text label(font, appearance.label);
    label.setCharacterSize(32 * resolutionScale);
    label.setFillColor(appearance.textColor);

    const sf::FloatRect bounds = label.getLocalBounds();

    /*
     * Calculate the scale required to fit the label inside the button.
     */
    constexpr float horizontalPadding = 0.1f;
    constexpr float verticalPadding = 0.15f;

    const float availableWidth =
      size.x * (1.f - horizontalPadding * 2.f) * resolutionScale;

    const float availableHeight =
      size.y * (1.f - verticalPadding * 2.f) * resolutionScale;

    float scale = 1.f;

    if (bounds.size.x > 0.f && bounds.size.y > 0.f) {
      scale = std::min(
        availableWidth / bounds.size.x,
        availableHeight / bounds.size.y
      );
    }

    label.setScale({ scale, scale });

    /*
     * Center the label inside the button.
     */
    label.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
      });

    label.setPosition({
        static_cast<float>(textureSize.x) / 2.f,
        static_cast<float>(textureSize.y) / 2.f
      });

    renderTexture.draw(label);
    renderTexture.display();

    /*
     * Copy the generated texture into an object owned by the component.
     */
    if (!textures.templateTexture.loadFromImage(
      renderTexture.getTexture().copyToImage()
    )) {
      throw std::runtime_error(
        "UIComponentFactory: failed to copy default button texture"
      );
    }

    /*
     * Create a transparent label texture.
     */
    sf::Image transparentImage(
      textureSize,
      sf::Color::Transparent
    );

    if (!textures.labelTexture.loadFromImage(transparentImage)) {
      throw std::runtime_error(
        "UIComponentFactory: failed to create default label texture"
      );
    }

    textures.templateTexture.setSmooth(true);
    textures.labelTexture.setSmooth(true);

    /*
     * Create identical textures for all button states.
     */
    button.addState("common", textures);
    button.addState("hovered", textures);
    button.addState("pressed", std::move(textures));
  }
