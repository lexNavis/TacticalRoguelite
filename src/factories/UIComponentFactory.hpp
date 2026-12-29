#pragma once
#include <memory>
#include <filesystem>
#include <SFML/System/Vector2.hpp>


class UIWindow;
class UIComponent;
class Button;
class RotaryKnob;
struct ActionConfig;
struct ComponentConfig;
struct DefaultAppearanceConfig;

class UIComponentFactory {

public:
    static std::unique_ptr<UIComponent> create(
        const ComponentConfig& config,
        const std::filesystem::path& windowRoot,
        UIWindow& window
    );
private:
  /*!
   *  @brief Creates Button object
   *  @param window Parent window
   *  @param config Config for button
   *  @param windowRoot Absolute path to window contents
   *  @returns Button object
   */
  static std::unique_ptr<UIComponent> createButton(
    UIWindow& window,
    const ComponentConfig& config,
    const std::filesystem::path& windowRoot
   );
  /*!
   *  @brief Create Widget object
   *  @param window Parent window
   *  @param config Config for rotary knob
   *  @param windowRoot Absolute path to window contents
   *  @returns Widget object
   */
  static std::unique_ptr<UIComponent> createWidget(
    UIWindow& window,
    const ComponentConfig& config,
    const std::filesystem::path& windowRoot
   );
  /*!
   *  @brief Create RotaryKnob object
   *  @param window Parent window
   *  @param config Config for rotary knob
   *  @param windowRoot Absolute path to window contents
   *  @returns RotaryKnob object
   */
  static std::unique_ptr<UIComponent> createRotaryKnob(
    UIWindow& window,
    const ComponentConfig& config,
    const std::filesystem::path& windowRoot
  );
  /*!
   *  
   */
  static void configureComponentCallback(
    UIComponent* component,
    UIWindow& window,
    const ActionConfig& action
  );
  /*!
   *  @brief Creates texture for button based on text information
   */
  static void addDefaultState(
    Button& button,
    const DefaultAppearanceConfig& appearance,
    sf::Vector2f size
  );
};