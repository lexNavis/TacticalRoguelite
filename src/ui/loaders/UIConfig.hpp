
#pragma once

#include <filesystem>
#include <string>
#include <vector>
#include <variant>
#include <optional>
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Color.hpp>

/*!
 * @brief Describes an action associated with a UI component.
 */
struct ActionConfig {
  std::string type;                                   /*!< @brief Action type identifier. */
  std::string target;                                 /*!< @brief Action target identifier. */
};

/*!
 * @brief Defines the generated default appearance of a button.
 */
struct DefaultAppearanceConfig {
  std::string label;                                  /*!< @brief Button text. */
  sf::Color backgroundColor;                          /*!< @brief Background color. */
  std::filesystem::path font;                         /*!< @brief Path to the font file. */
  sf::Color textColor;                                /*!< @brief Text color. */
  sf::Color borderColor;                              /*!< @brief Border color. */
  float borderThickness = 0.f;                        /*!< @brief Border thickness. */
};
/*!
 * @brief Contains configuration specific to a widget state.
 */
struct WidgetStateConfig {
  std::string name;
  std::string texture;
};
/*!
 * @brief Contains configuration specific to a widget component.
 */
struct WidgetConfig {
  std::string initialState;                                /*!< @brief First state by default */
  std::vector<WidgetStateConfig> states; /*!< @brief Pairs: state name + texture, which should be shown */
};
/*!
 * @brief Contains configuration specific to a button component.
 */
struct ButtonConfig {
  std::optional<ActionConfig> action;                 /*!< @brief Action executed when the button is activated. */
  std::optional<DefaultAppearanceConfig> defaultAppearance; /*!< @brief Optional generated default appearance. */
};

/*!
 * @brief Describes a single rotary knob state.
 */
struct RotaryKnobStateConfig {
  std::optional<std::string> name;       /*!< @brief Optional preview image path. */
};

/*!
 * @brief Contains configuration specific to a rotary knob component.
 */
struct RotaryKnobConfig {
  unsigned int maxStates = 0;                         /*!< @brief Maximum number of visual positions per full rotation. */
  unsigned int statesCount = 0;                       /*!< @brief Number of available states. */
  std::vector<RotaryKnobStateConfig> states;          /*!< @brief Available rotary knob states. */
  std::optional<ActionConfig> action;                 /*!< @brief Action associated with this knob. */
};

using ComponentSpecificConfig = std::variant<
  ButtonConfig,
  RotaryKnobConfig,
  WidgetConfig
>;

/*!
 * @brief Contains common configuration shared by all UI components.
 */
struct ComponentConfig {
  std::string type;                                   /*!< @brief Component type identifier. */
  std::string name;                                   /*!< @brief Unique component name within its window. */
  sf::Vector2f position;                              /*!< @brief Component position. */
  sf::Vector2f size;                                  /*!< @brief Component dimensions. */
  ComponentSpecificConfig specific;                   /*!< @brief Component-specific configuration. */
};

/*!
 * @brief Contains configuration for a UI window.
 */
struct WindowConfig {
  std::string window;                                 /*!< @brief Window name. */
  std::filesystem::path background;                   /*!< @brief Path to the window background image. */
  sf::Vector2f size;                                  /*!< @brief Window dimensions. */
  std::filesystem::path windowRoot;                   /*!< @brief Root directory for window resources. */
  std::vector<ComponentConfig> components;            /*!< @brief Components belonging to the window. */
};

/*!
 * @brief Contains configuration for the application screen.
 */
struct ScreenConfig {
  std::string title;                                  /*!< @brief Application window title. */
  unsigned int width;                                 /*!< @brief Screen width. */
  unsigned int height;                                /*!< @brief Screen height. */
  std::string initialWindow;                          /*!< @brief Name of the initially opened window. */
  std::vector<std::filesystem::path> imports;         /*!< @brief Imported configuration file paths. */
};
