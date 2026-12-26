
#include "UIConfigLoader.hpp"

#include <nlohmann/json.hpp>

#include <fstream>
#include <limits>
#include <cmath>
#include <stdexcept>
#include <unordered_set>
#include <utility>
#include <iostream>
#include <optional>
#include <cstdint>
#include <SFML/Graphics/Color.hpp>

using json = nlohmann::json;

namespace {

  json readJson(const std::filesystem::path& path)
  {
    std::ifstream file(path);

    if (!file.is_open()) {
      throw std::runtime_error(
        "Cannot open config file: " + path.string()
      );
    }

    try {
      json data;
      file >> data;
      return data;
    }
    catch (const json::exception& e) {
      throw std::runtime_error(
        "Invalid JSON in file '" + path.string() +
        "': " + e.what()
      );
    }
  }

  void requireObject(
    const json& data,
    const std::string& context
  )
  {
    if (!data.is_object()) {
      throw std::runtime_error(
        context + " must be a JSON object"
      );
    }
  }

  void requireField(
    const json& data,
    const std::string& field,
    const std::string& context
  )
  {
    if (!data.contains(field)) {
      throw std::runtime_error(
        context + " is missing required field '" + field + "'"
      );
    }
  }

  std::string readString(
    const json& data,
    const std::string& field,
    const std::string& context
  )
  {
    requireField(data, field, context);

    if (!data[field].is_string()) {
      throw std::runtime_error(
        context + "." + field + " must be a string"
      );
    }

    std::string value = data[field].get<std::string>();

    if (value.empty()) {
      throw std::runtime_error(
        context + "." + field + " cannot be empty"
      );
    }

    return value;
  }

  unsigned int readUnsigned(
    const json& data,
    const std::string& field,
    const std::string& context
  )
  {
    requireField(data, field, context);

    if (!data[field].is_number_integer()) {
      throw std::runtime_error(
        context + "." + field + " must be an integer"
      );
    }

    const auto value = data[field].get<long long>();

    if (value <= 0 ||
      value > std::numeric_limits<unsigned int>::max()) {
      throw std::runtime_error(
        context + "." + field + " is out of range"
      );
    }

    return static_cast<unsigned int>(value);
  }

  float readFloat(
    const json& data,
    const std::string& field,
    const std::string& context
  )
  {
    requireField(data, field, context);

    if (!data[field].is_number()) {
      throw std::runtime_error(
        context + "." + field + " must be a number"
      );
    }

    const float value = data[field].get<float>();

    if (!std::isfinite(value)) {
      throw std::runtime_error(
        context + "." + field + " must be finite"
      );
    }

    return value;
  }

  sf::Vector2f readVector(
    const json& data,
    const std::string& field,
    const std::string& context,
    bool requirePositive
  )
  {
    requireField(data, field, context);

    const json& vector = data[field];

    requireObject(vector, context + "." + field);

    const float x = readFloat(
      vector, "x", context + "." + field
    );

    const float y = readFloat(
      vector, "y", context + "." + field
    );

    if (requirePositive && (x <= 0.f || y <= 0.f)) {
      throw std::runtime_error(
        context + "." + field + " values must be positive"
      );
    }

    return { x, y };
  }

  sf::Color readColor(
    const json& data,
    const std::string& context
  )
  {

    if (data.is_string()) {
      const std::string colorName = data.get<std::string>();

      if (colorName == "transparent") {
        return sf::Color::Transparent;
      }

      throw std::runtime_error(
        context + " contains an unknown color: " + colorName
      );
    }

    requireObject(data, context);

    auto readChannel = [&](const std::string& field) -> std::uint8_t {
      requireField(data, field, context);

      const json& value = data[field];

      if (value.is_number_unsigned()) {
        const auto channel = value.get<std::uint64_t>();

        if (channel > 255) {
          throw std::runtime_error(
            context + "." + field + " must be between 0 and 255"
          );
        }

        return static_cast<std::uint8_t>(channel);
      }

      if (!value.is_number_integer()) {
        throw std::runtime_error(
          context + "." + field + " must be an integer"
        );
      }

      const auto channel = value.get<std::int64_t>();

      if (channel < 0 || channel > 255) {
        throw std::runtime_error(
          context + "." + field + " must be between 0 and 255"
        );
      }

      return static_cast<std::uint8_t>(channel);
      };

    return {
        readChannel("r"),
        readChannel("g"),
        readChannel("b"),
        readChannel("a")
    };
  }

  std::filesystem::path resolvePath(
    const std::filesystem::path& projectRoot,
    const std::string& path
  )
  {
    std::filesystem::path result(path);

    if (result.is_relative()) {
      result = projectRoot / result;
    }

    return std::filesystem::absolute(result).lexically_normal();
  }

  DefaultAppearanceConfig parseDefaultAppearance(
    const json& data,
    const std::filesystem::path& projectRoot,
    const std::string& context
  )
  {
    requireObject(data, context);

    DefaultAppearanceConfig config;

    config.label = readString(data, "label", context);

    requireField(data, "background_color", context);
    config.backgroundColor = readColor(
      data.at("background_color"),
      context + ".background_color"
    );

    config.font = resolvePath(
      projectRoot,
      readString(data, "font", context)
    );

    requireField(data, "text_color", context);
    config.textColor = readColor(
      data.at("text_color"),
      context + ".text_color"
    );

    requireField(data, "border_color", context);
    config.borderColor = readColor(
      data.at("border_color"),
      context + ".border_color"
    );

    config.borderThickness = readFloat(
      data, "border_thickness", context
    );

    if (config.borderThickness < 0.f) {
      throw std::runtime_error(
        context + ".border_thickness cannot be negative"
      );
    }

    return config;
  }

  std::optional<ActionConfig> parseAction(
    const json& data,
    const std::string& context
  )
  {
    if (data.is_null()) {
      return std::nullopt;
    }

    if (!data.is_object()) {
      std::cerr << "Warning: " << context
        << " must be an object\n";
      return std::nullopt;
    }

    ActionConfig action;
    action.type = data.value("type", "unknown");
    action.target = data.value("target", "unknown");

    return action;
  }

  ScreenConfig parseScreenConfig(
    const json& data,
    const std::filesystem::path& projectRoot
  )
  {
    const std::string context = "ScreenConfig";

    requireObject(data, context);

    ScreenConfig config;

    config.title = readString(data, "title", context);
    config.width = readUnsigned(data, "width", context);
    config.height = readUnsigned(data, "height", context);
    config.initialWindow = readString(
      data, "initial_window", context
    );

    requireField(data, "imports", context);

    if (!data["imports"].is_array()) {
      throw std::runtime_error(
        context + ".imports must be an array"
      );
    }

    if (data["imports"].empty()) {
      throw std::runtime_error(
        context + ".imports cannot be empty"
      );
    }

    for (const auto & import : data["imports"]) {
      if (!import.is_string() ||
import.get<std::string>().empty()) {
        throw std::runtime_error(
          context + ".imports must contain non-empty strings"
        );
      }

      config.imports.push_back(
        resolvePath(projectRoot, import.get<std::string>())
      );
    }

    return config;
  }

  RotaryKnobConfig parseRotaryKnobConfig(
    const json& data,
    const std::filesystem::path& windowRoot,
    const std::string& context
  )
  {
    requireObject(data, context);

    RotaryKnobConfig config;

    config.maxStates = readUnsigned(
      data, "max_states", context
    );

    config.statesCount = readUnsigned(
      data, "states_count", context
    );

    if (config.statesCount > config.maxStates) {
      throw std::runtime_error(
        context + ".states_count cannot exceed max_states"
      );
    }

    requireField(data, "states", context);

    if (!data["states"].is_array()) {
      throw std::runtime_error(
        context + ".states must be an array"
      );
    }

    if (data["states"].size() != config.statesCount) {
      throw std::runtime_error(
        context + ".states size must match states_count"
      );
    }

    for (std::size_t i = 0; i < data["states"].size(); ++i) {
      const json& stateData = data["states"][i];

      const std::string stateContext =
        context + ".states[" + std::to_string(i) + "]";

      requireObject(stateData, stateContext);

      RotaryKnobStateConfig state;

      if (stateData.contains("preview") &&
        !stateData["preview"].is_null()) {

        if (!stateData["preview"].is_string()) {
          throw std::runtime_error(
            stateContext + ".preview must be a string or null"
          );
        }

        const std::string preview =
          stateData["preview"].get<std::string>();

        if (preview.empty()) {
          throw std::runtime_error(
            stateContext + ".preview cannot be empty"
          );
        }

        const std::filesystem::path previewPath(preview);

        if (previewPath.is_absolute()) {
          throw std::runtime_error(
            stateContext + ".preview must be relative to window_root"
          );
        }

        state.preview = resolvePath(windowRoot, preview);
      }

      if (stateData.contains("action")) {
        state.action = parseAction(
          stateData["action"],
          stateContext + ".action"
        );
      }

      config.states.push_back(std::move(state));
    }

    return config;
  }

  WindowConfig parseWindowConfig(
    const json& data,
    const std::filesystem::path& projectRoot,
    sf::Vector2f screenSize
  )
  {
    const std::string context = "WindowConfig";

    requireObject(data, context);

    WindowConfig config;

    config.window = readString(data, "window", context);

    const std::string windowRoot = readString(
      data, "window_root", context
    );

    config.windowRoot = resolvePath(projectRoot, windowRoot);

    /* Path is relative to window_root. */
    config.background = std::filesystem::path(
      readString(data, "background", context)
    ).lexically_normal();

    if (config.background.is_absolute()) {
      throw std::runtime_error(
        context + ".background must be relative to window_root"
      );
    }

    config.size = screenSize;

    requireField(data, "components", context);

    if (!data["components"].is_array()) {
      throw std::runtime_error(
        context + ".components must be an array"
      );
    }

    std::unordered_set<std::string> componentNames;

    for (std::size_t i = 0; i < data["components"].size(); ++i) {
      const json& componentData = data["components"][i];

      const std::string componentContext =
        context + ".components[" + std::to_string(i) + "]";

      requireObject(componentData, componentContext);

      ComponentConfig component;

      component.type = readString(
        componentData, "type", componentContext
      );

      component.name = readString(
        componentData, "name", componentContext
      );

      component.position = readVector(
        componentData, "position", componentContext, false
      );

      component.size = readVector(
        componentData, "size", componentContext, true
      );

      if (!componentNames.insert(component.name).second) {
        throw std::runtime_error(
          "Duplicate component name '" + component.name +
          "' in window '" + config.window + "'"
        );
      }

      if (component.type == "button") {
        ButtonConfig buttonConfig;

        if (componentData.contains("action")) {
          buttonConfig.action = parseAction(
            componentData["action"],
            componentContext + ".action"
          );
        }

        if (componentData.contains("default")) {
          buttonConfig.defaultAppearance = parseDefaultAppearance(
            componentData.at("default"),
            projectRoot,
            componentContext + ".default"
          );
        }

        component.specific = std::move(buttonConfig);
      }
      else if (component.type == "rotary_knob") {
        if (componentData.contains("action")) {
          throw std::runtime_error(
            componentContext +
            ".action must be defined inside rotary_knob states"
          );
        }

        if (componentData.contains("default")) {
          throw std::runtime_error(
            componentContext +
            ".default is only supported for button components"
          );
        }

        component.specific = parseRotaryKnobConfig(
          componentData,
          config.windowRoot,
          componentContext
        );
      }
      else {
        throw std::runtime_error(
          "Unknown component type '" + component.type +
          "' in " + componentContext
        );
      }

      config.components.push_back(std::move(component));
    }

    return config;
  }

} // namespace

UIConfigLoader::UIConfigLoader(
  std::filesystem::path projectRoot
)
  : m_projectRoot(
    std::filesystem::absolute(projectRoot).lexically_normal()
  )
{
}

void UIConfigLoader::load(
  const std::filesystem::path& screenConfigPath
)
{
  const auto resolvedScreenPath = resolvePath(
    m_projectRoot,
    screenConfigPath.string()
  );

  const json screenData = readJson(resolvedScreenPath);

  ScreenConfig screenConfig = parseScreenConfig(
    screenData,
    m_projectRoot
  );

  std::unordered_map<std::string, WindowConfig> windowConfigs;

  const sf::Vector2f screenSize{
      static_cast<float>(screenConfig.width),
      static_cast<float>(screenConfig.height)
  };

  for (const auto& importPath : screenConfig.imports) {
    const json windowData = readJson(importPath);

    WindowConfig windowConfig = parseWindowConfig(
      windowData,
      m_projectRoot,
      screenSize
    );

    const std::string windowName = windowConfig.window;

    if (!windowConfigs.emplace(
      windowName,
      std::move(windowConfig)
    ).second) {
      throw std::runtime_error(
        "Duplicate window configuration: " + windowName
      );
    }
  }

  if (!windowConfigs.contains(screenConfig.initialWindow)) {
    throw std::runtime_error(
      "Initial window '" + screenConfig.initialWindow +
      "' was not found in imported configurations"
    );
  }

  // Обновляем состояние загрузчика только после успешной загрузки всего.
  m_screenConfig = std::move(screenConfig);
  m_windowConfigs = std::move(windowConfigs);
}

const ScreenConfig& UIConfigLoader::getScreenConfig() const
{
  return m_screenConfig;
}

const WindowConfig& UIConfigLoader::getWindowConfig(
  const std::string& windowName
) const
{
  const auto it = m_windowConfigs.find(windowName);

  if (it == m_windowConfigs.end()) {
    throw std::out_of_range(
      "Window configuration not found: " + windowName
    );
  }

  return it->second;
}
