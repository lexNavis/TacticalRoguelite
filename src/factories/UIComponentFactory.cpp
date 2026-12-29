
#include "UIComponentFactory.hpp"
#include "ui/loaders/UIConfig.hpp"
#include "ui/components/UIComponent.hpp"
#include "ui/components/Button.hpp"
#include "ui/components/RotaryKnob.hpp"
#include "ui/components/Widget.hpp"
#include "ui/windows/UIWindow.hpp"
#include "ui/UIScreen.hpp"

#include <SFML/Graphics.hpp>
#include <SFML/System/Vector2.hpp>

#include <stdexcept>
#include <memory>
#include <filesystem>
#include <string>
#include <utility>

#include "ui/loaders/UIConfig.hpp"

std::unique_ptr<UIComponent> UIComponentFactory::create(
  const ComponentConfig& config,
  const std::filesystem::path& windowRoot,
  UIWindow& window
)
{
  if (config.type == "button") {
    return createButton(window, config, windowRoot);
  }
  
  else if (config.type == "rotary_knob") {
    return createRotaryKnob(window, config, windowRoot);
  }

  else if (config.type == "widget") {
    return createWidget(window, config, windowRoot);
  }
  throw std::invalid_argument(
    "UIComponentFactory: unknown component type: " + config.type
  );

}

std::unique_ptr<UIComponent> UIComponentFactory::createButton(
  UIWindow& window,
  const ComponentConfig& config,
  const std::filesystem::path& windowRoot
 )
{
  auto button = std::make_unique<Button>(
    window,
    config.name,
    config.position,
    config.size
  );
  /*
   * Configure the button callback if an action is specified.
   */
  const ButtonConfig* cfg = std::get_if<ButtonConfig>(&config.specific);
  if (!cfg) {
    throw std::runtime_error(
      "Component type and specific config do not match"
    );
  }
  if (cfg->action) {
    const auto& action = *cfg->action;
    /* Get parent window to retrieve pointer to main screen */
    /* Set callback based on action type */
    configureComponentCallback(button.get(), window, action);
  }
  /*
   * Select the texture creation method:
   * generate textures from the default configuration
   * or load existing texture files.
   */
  if (cfg->defaultAppearance) {
    addDefaultState(*button, *cfg->defaultAppearance, config.size);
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

      const std::string stateName =
        entry.path().filename().string();

      const auto state = Button::stateFromKey(stateName);

      if (!state.has_value()) {
        throw std::runtime_error(
          "UIComponentFactory: unknown button state '" + stateName +
          "' for button '" + config.name + "'"
        );
      }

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

      button->addState(*state, std::move(textures));
    }
  }

  button->setState(Button::State::Common);

  return button;
}

std::unique_ptr<UIComponent> UIComponentFactory::createWidget(
  UIWindow& window,
  const ComponentConfig& config,
  const std::filesystem::path& windowRoot
)
{
  auto widget = std::make_unique<Widget>(
    window,
    config.name,
    config.position,
    config.size
  );

  /*
  * Load the widget's textures.
  */
  const auto statesRoot =
    windowRoot / "widgets" / config.name / "export";

  /* Load states and textures */
  const WidgetConfig *cfg = std::get_if<WidgetConfig>(&config.specific);
  if (!cfg) {
    throw std::runtime_error(
      "Component type and specific config do not match"
    );
  }
  /* Go through pairs : state name - filename */
  for (const WidgetStateConfig& state : cfg->states) {
    UIComponent::ComponentTextures textures;
    std::filesystem::path texturePath = statesRoot / state.texture;
    if (!textures.templateTexture.loadFromFile(texturePath)) {
      throw std::runtime_error(
        "UIComponentFactory: failed to load texture: " +
        texturePath.string()
      );
    }
    widget->addState(state.name, textures);
  }
  /* Set default state */
  widget->applyStateTextures(cfg->initialState);

  return widget;
}

std::unique_ptr<UIComponent> UIComponentFactory::createRotaryKnob(
  UIWindow& window,
  const ComponentConfig& config,
  const std::filesystem::path& windowRoot
)
{
  const RotaryKnobConfig* cfg = std::get_if<RotaryKnobConfig>(&config.specific);
  if (!cfg) {
    throw std::runtime_error(
      "Component type and specific config do not match"
    );
  }

  auto knob = std::make_unique<RotaryKnob>(
    window,
    config.name,
    cfg->statesCount,
    cfg->maxStates,
    config.position,
    config.size
  );

  /*
  * Load the rotary knob texture.
  */
  const auto statesRoot =
    windowRoot / "rotary_knobs" / config.name / "export";

  const auto templatePath = statesRoot / "template.png";

  UIComponent::ComponentTextures textures;

  if (!textures.templateTexture.loadFromFile(templatePath)) {
    throw std::runtime_error(
      "UIComponentFactory: failed to load texture: " +
      templatePath.string()
    );
  }
  /*!
   *  Register callback
   */
  if (cfg->action) {
    const auto& action = *cfg->action;
    /* Get parent window to retrieve pointer to main screen */
    /* Set callback based on action type */
    configureComponentCallback(knob.get(), window, action);
  }
  /*
   * Register identical textures for all rotary knob states.
   */
  bool isFirstState = true;

  for (const RotaryKnobStateConfig& state : cfg->states) {
    if (!state.name) {
      throw std::runtime_error(
        "RotaryKnob '" + config.name + "': state name is missing"
      );
    }

    knob->addState(*state.name, textures);

    if (isFirstState) {
      knob->setState(*state.name);
      isFirstState = false;
    }
  }

  knob->setPosition({
    config.position.x + config.size.x / 2.f,
    config.position.y + config.size.y / 2.f
    });

  return knob;
}

void UIComponentFactory::configureComponentCallback(
  UIComponent* component,
  UIWindow& window,
  const ActionConfig& action
)
{
  if (action.type == "open_window") {
    component->setCallback([
      windowPtr = &window,
        target = action.target
    ]() {
        windowPtr->getScreen().openWindow(target);
      });
  }
  else if (action.type == "close_window") {
    component->setCallback([
      windowPtr = &window
    ]() {
        windowPtr->getScreen().closeActiveWindow();
      });
  }
  else if (action.type == "exit") {
    component->setCallback([
      windowPtr = &window
    ]() {
        windowPtr->getScreen().requestExit();
      });
  }
  else if (action.type == "switch_state") {
    /* Try to find target component in same window */
    const std::vector<std::unique_ptr<UIComponent>>& components = window.getComponents();
    UIComponent *target = nullptr;
    for (const std::unique_ptr<UIComponent>& component : window.getComponents()) {
      if (component->getName() == action.target) {
        target = component.get();
        break;
      }
    }
    /* Throw error, if target is not found */
    if (!target) {
      throw std::invalid_argument(
        "UIComponentFactory: Unknown target: " + action.target
      );
    }
    component->setCallback(
      [target, component]() {
        target->setState(component->getState());
      }
    );
  }
  else {
    throw std::invalid_argument(
      "UIComponentFactory: unknown action type: " +
      action.type
    );
  }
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
    button.addState(Button::State::Common, textures);
    button.addState(Button::State::Hovered, textures);
    button.addState(Button::State::Pressed, std::move(textures));
  }
