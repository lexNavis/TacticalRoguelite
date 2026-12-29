// UIConfigLoader.cpp parses and validates JSON UI configuration.
// Errors are thrown as std::runtime_error with an exact context path.

#include "UIConfigLoader.hpp"

#include <nlohmann/json.hpp>

#include <fstream>
#include <limits>
#include <cmath>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <iostream>
#include <optional>
#include <cstdint>
#include <SFML/Graphics/Color.hpp>

using json = nlohmann::json;

namespace {

/* ─── 1. Error construction helpers ─── */
// Every throw in this file is built through one of these helpers,
// so the message shape stays identical everywhere.

// emits "<context>.<field> must be <expected>"
[[noreturn]] inline void throwInvalidType(
    const std::string& context,
    const std::string& field,
    const std::string& expected
)
{
    throw std::runtime_error(
        context + "." + field + " must be " + expected
    );
}

// emits "<context>.<field> <reason>"
[[noreturn]] inline void throwInvalidValue(
    const std::string& context,
    const std::string& field,
    const std::string& reason
)
{
    throw std::runtime_error(
        context + "." + field + " " + reason
    );
}

// emits "<context> <reason>"
[[noreturn]] inline void throwContextError(
    const std::string& context,
    const std::string& reason
)
{
    throw std::runtime_error(context + " " + reason);
}

// emits "<context> is missing required field '<field>'"
[[noreturn]] inline void throwMissingField(
    const std::string& context,
    const std::string& field
)
{
    throw std::runtime_error(
        context + " is missing required field '" + field + "'"
    );
}

// standalone message, no context prefix — for duplicates / unknown type
[[noreturn]] inline void throwConfigError(
    const std::string& reason
)
{
    throw std::runtime_error(reason);
}

// ─── 2. JSON primitives ───

// Reads and parses a JSON file; throws on read/parse failure.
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

// Throws if the object does not contain the field.
void requireField(
  const json& data,
  const std::string& field,
  const std::string& context
)
{
  if (!data.contains(field)) {
    throwMissingField(context, field);
  }
}

// Throws if the data field is not a JSON object.
void requireObject(
  const json& data,
  const std::string& field,
  const std::string& context
)
{ 
  requireField(data, field, context + "." + field);
  if (!data.is_object()) {
    throwContextError(context, "must be a JSON object");
  }
}

void requireObject(
    const json& data,
    const std::string& context
)
{
    if (!data.is_object()) {
        throwContextError(context, "must be a JSON object");
    }
}

// Throws if the value is missing or empty; otherwise returns the string.
std::string readString(
    const json& data,
    const std::string& field,
    const std::string& context
)
{
    requireField(data, field, context);

    if (!data[field].is_string()) {
        throwInvalidType(context, field, "a string");
    }

    std::string value = data[field].get<std::string>();

    if (value.empty()) {
        throwInvalidValue(context, field, "cannot be empty");
    }

    return value;
}

// Positive integers only; anything <= 0 is rejected as out of range.
unsigned int readUnsigned(
    const json& data,
    const std::string& field,
    const std::string& context
)
{
    requireField(data, field, context);

    if (!data[field].is_number_integer()) {
        throwInvalidType(context, field, "an integer");
    }

    const auto value = data[field].get<long long>();

    if (value <= 0 ||
        value > std::numeric_limits<unsigned int>::max()) {
        throwInvalidValue(context, field, "is out of range");
    }

    return static_cast<unsigned int>(value);
}

// Throws if missing, or not a number/finite.
float readFloat(
    const json& data,
    const std::string& field,
    const std::string& context
)
{
    requireField(data, field, context);

    if (!data[field].is_number()) {
        throwInvalidType(context, field, "a number");
    }

    const float value = data[field].get<float>();

    if (!std::isfinite(value)) {
        throwInvalidValue(context, field, "must be finite");
    }

    return value;
}

// Throws if missing x/y, or if required-positive values are not positive.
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
        throwInvalidValue(context, field, "values must be positive");
    }

    return { x, y };
}

// Throws on unknown color name or invalid channel range.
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

        throwContextError(
            context,
            "contains an unknown color: " + colorName
        );
    }

    requireObject(data, context);

    auto readChannel = [&](const std::string& field) -> std::uint8_t {
        requireField(data, field, context);

        const json& value = data[field];

        if (value.is_number_unsigned()) {
            const auto channel = value.get<std::uint64_t>();

            if (channel > 255) {
                throwInvalidValue(
                    context, field, "must be between 0 and 255"
                );
            }

            return static_cast<std::uint8_t>(channel);
        }

        if (!value.is_number_integer()) {
            throwInvalidType(context, field, "an integer");
        }

        const auto channel = value.get<std::int64_t>();

        if (channel < 0 || channel > 255) {
            throwInvalidValue(
                context, field, "must be between 0 and 255"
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

// ─── 3. Path resolution ───

// Relative paths are joined to base and normalized; absolute paths pass through.
std::filesystem::path resolvePath(
    const std::filesystem::path& base,
    const std::string& path
)
{
    std::filesystem::path result(path);

    if (result.is_relative()) {
        result = base / result;
    }

    return std::filesystem::absolute(result).lexically_normal();
}

// ─── 4. Section parsers ───

// Builds label, colors, font path and non-negative border thickness.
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
        throwInvalidValue(
            context, "border_thickness", "cannot be negative"
        );
    }

    return config;
}

// `type` is required and non-empty; `target` is optional (absent/null -> empty string).
// Existence/self-reference validation happens in load().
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

    /* Type is required: missing/not string/empty → throw. */
    if (!data.contains("type") || data["type"].is_null()) {
        throwMissingField(context, "type");
    }

    if (!data["type"].is_string()) {
        throwInvalidType(context, "type", "a string");
    }

    const auto type = data["type"].get<std::string>();

    if (type.empty()) {
        throwInvalidValue(context, "type", "cannot be empty");
    }

    /* Target is optional: absent/null/empty → empty string. */
    std::string target;

    if (data.contains("target") && !data["target"].is_null()) {
        if (!data["target"].is_string()) {
            throwInvalidType(context, "target", "a string");
        }

        target = data["target"].get<std::string>();
    }

    ActionConfig action{ type, target };
    return action;
}

// Reads title/resolution/initial window and resolves import paths.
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
        throwContextError(
            context + ".imports", "must be an array"
        );
    }

    if (data["imports"].empty()) {
        throwContextError(
            context + ".imports", "cannot be empty"
        );
    }

    for (const auto& import : data["imports"]) {
        if (!import.is_string() ||
            import.get<std::string>().empty()) {
            throwContextError(
                context + ".imports",
                "must contain non-empty strings"
            );
        }

        config.imports.push_back(
            resolvePath(projectRoot, import.get<std::string>())
        );
    }

    return config;
}

// Validates states_count <= max_states and states.size() == states_count.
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
        throwContextError(
            context + ".states_count",
            "cannot exceed max_states"
        );
    }

    /* Parse knob action */
    requireObject(data, "action", context);
    config.action = parseAction(data["action"], context + ".action");
 
    if (!data["states"].is_array()) {
        throwContextError(
            context + ".states", "must be an array"
        );
    }

    if (data["states"].size() != config.statesCount) {
        throwContextError(
            context + ".states",
            "size must match states_count"
        );
    }

    for (std::size_t i = 0; i < data["states"].size(); ++i) {
        const json& stateData = data["states"][i];

        const std::string stateContext =
            context + ".states[" + std::to_string(i) + "]";

        requireObject(stateData, stateContext);

        RotaryKnobStateConfig state;

        if (stateData.contains("name") &&
            !stateData["name"].is_null()) {

            if (!stateData["name"].is_string()) {
                throwContextError(
                    stateContext + ".name",
                    "must be a string or null"
                );
            }

            const std::string name =
                stateData["name"].get<std::string>();

            if (name.empty()) {
                throwInvalidValue(
                    stateContext, "name", "cannot be empty"
                );
            }

            state.name = name;
        }

        config.states.push_back(std::move(state));
    }

    return config;
}

WidgetConfig parseWidgetConfig(
  const json& data,
  const std::filesystem::path& windowRoot,
  const std::string& context
)
{
  requireObject(data, context);

  WidgetConfig config;

  requireField(data, "initial_state", context);

  config.initialState = readString(
    data, "initial_state", context
  );

  requireField(data, "states", context);

  if (!data["states"].is_array()) {
    throwContextError(
      context + ".states", "must be an array"
    );
  }

  for (std::size_t i = 0; i < data["states"].size(); ++i) {
    const json& stateData = data["states"][i];

    const std::string stateContext =
      context + ".states[" + std::to_string(i) + "]";

    requireObject(stateData, stateContext);
    WidgetStateConfig state;
    requireField(stateData, "name", stateContext);
    state.name = readString(stateData, "name", stateContext);
    requireField(stateData, "texture", stateContext);
    state.texture = readString(stateData, "texture", stateContext);
    config.states.push_back(state);
  }

  return config;
}

// Reads window / window_root / background and each component with per-type specifics.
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

    /* Background path is relative to window_root. */
    config.background = std::filesystem::path(
        readString(data, "background", context)
    ).lexically_normal();

    if (config.background.is_absolute()) {
        throwContextError(
            context + ".background",
            "must be relative to window_root"
        );
    }

    config.size = screenSize;

    requireField(data, "components", context);

    if (!data["components"].is_array()) {
        throwContextError(
            context + ".components", "must be an array"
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
            throwConfigError(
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

            component.specific = parseRotaryKnobConfig(
                componentData,
                config.windowRoot,
                componentContext
            );
        }
        else if (component.type == "widget") {

          component.specific = parseWidgetConfig(
            componentData,
            config.windowRoot,
            componentContext
          );
        }
        else {
            throwConfigError(
                "Unknown component type '" + component.type +
                "' in " + componentContext
            );
        }

        config.components.push_back(std::move(component));
    }

    return config;
}

/* 5. Action validation
 *
 * open_window: target is required, must not equal the current window and
 *              must exist in the imported configurations.
 * close_window / exit: target is not allowed.
 * Any other type: warn only, do not fail the load.
 */

// Throws for inconsistent action: empty target, self-reference, unknown
// target on open_window; a target for close_window / exit. Warns on unknown type.
void validateAction(
    const ActionConfig& action,
    const std::string& context,
    const std::string& currentWindow,
    const std::unordered_set<std::string>& windowNames
)
{
    if (action.type == "open_window") {
        if (action.target.empty()) {
            throwContextError(
                context,
                "action 'open_window': target must be defined"
            );
        }

        if (action.target == currentWindow) {
            throwContextError(
                context,
                "action 'open_window': target must not reference the current window"
            );
        }

        if (!windowNames.contains(action.target)) {
            throwContextError(
                context,
                "action 'open_window': target '" + action.target +
                "' is not defined in imported configurations"
            );
        }
        return;
    }

    if (action.type == "close_window" || action.type == "exit") {
        if (!action.target.empty()) {
            throwContextError(
                context,
                "action '" + action.type +
                "' does not accept a target"
            );
        }
        return;
    }

    std::cerr << "Warning: " << context
        << ": unknown action type '" << action.type << "' (ignored)\n";
}

// Walks every component action and validates it against the loaded window set.
void validateWindowActions(
    const std::unordered_map<std::string, WindowConfig>& windowConfigs
)
{
    std::unordered_set<std::string> windowNames;
    windowNames.reserve(windowConfigs.size());

    for (const auto& [name, window] : windowConfigs) {
        windowNames.insert(name);
    }

    for (const auto& [windowName, window] : windowConfigs) {
        for (const auto& component : window.components) {
            const std::string context =
                "Window '" + windowName + "', component '" +
                component.name + "'";

            if (const auto* buttonConfig =
                    std::get_if<ButtonConfig>(&component.specific)) {

                if (buttonConfig->action.has_value()) {
                    validateAction(
                        *buttonConfig->action,
                        context,
                        windowName,
                        windowNames
                    );
                }
            }
            //else if (const auto* knobConfig =
            //        std::get_if<RotaryKnobConfig>(&component.specific)) {

            //    for (std::size_t i = 0; i < knobConfig->states.size(); ++i) {
            //        if (knobConfig->states[i].action.has_value()) {
            //            validateAction(
            //                *knobConfig->states[i].action,
            //                context + ", state " + std::to_string(i),
            //                windowName,
            //                windowNames
            //            );
            //        }
            //    }
            //}
        }
    }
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
            throwConfigError(
                "Duplicate window configuration: " + windowName
            );
        }
    }

    if (!windowConfigs.contains(screenConfig.initialWindow)) {
        throwConfigError(
            "Initial window '" + screenConfig.initialWindow +
            "' was not found in imported configurations"
        );
    }

    /* Validate that every action points to a known window. */
    validateWindowActions(windowConfigs);

    /* Store the validated configurations. */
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
