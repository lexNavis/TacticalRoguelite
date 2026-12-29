#pragma once

#include "SFML/Graphics.hpp"

#include <filesystem>
#include <optional>
#include <string>
#include <unordered_map>
#include <functional>

#include "ui/UIEvent.hpp"

class UIWindow;
class UIComponentFactory;

/*!
 *  @brief Class for all app's components
 */
class UIComponent {
  friend class UIComponentFactory;

protected:
  /*!
   *  @brief Textures belonging to a component state
   */
  struct ComponentTextures {
    sf::Texture templateTexture;
    sf::Texture labelTexture;
  };

public:
  using Callback = std::function<void()>;

  UIComponent(
    UIWindow& window,
    std::string newName,
    sf::Vector2f newPosition = { 0.f, 0.f },
    sf::Vector2f newSize = { 400.f, 400.f }
  );

  virtual ~UIComponent() = default;

  /*!
   *  @brief Set callback function
   */
  void setCallback(Callback callback);

  /*!
   *  @brief Get component name
   */
  const std::string& getName() const;

  /*!
   *  @brief Get component position (top-left corner)
   */
  const sf::Vector2f& getPosition() const;

  /*!
   *  @brief Set component top-left corner
   */
  virtual void setPosition(sf::Vector2f newPosition);

  /*!
   *  @brief Get component size
   */
  const sf::Vector2f& getSize() const;

  /*!
   *  @brief Set component size
   */
  virtual void setSize(sf::Vector2f newSize);

  /*!
   *  @brief Return component global bounds
   */
  virtual sf::FloatRect getBounds() const;

  /*!
   *  @brief Set active component state
   */
  void setState(const std::string& state);

  /*!
   *  @brief Get active component state
   */
  const std::string& getState() const;

  /*!
   *  @brief Draw component
   */
  virtual void render(sf::RenderTarget& target) const;

  /*!
   *  @brief Dispatch event to the matching onPointer* hook
   */
  void handleEvent(const UIEvent& event);

  /*!
   *  @brief Called by UIWindow when the component stops being active
   */
  virtual void resetState() {}

  UIWindow& getWindow();

protected:
  virtual void onPointerEnter(const UIEvent& event) {}
  virtual void onPointerLeave(const UIEvent& event) {}
  virtual void onPointerPress(const UIEvent& event) {}
  virtual void onPointerRelease(const UIEvent& event) {}
  virtual void onPointerClick(const UIEvent& event) {}
  virtual void onPointerMove(const UIEvent& event) {}

  /*!
   *  @brief Signal of state change
   */
  void notify();

  /*!
   *  @brief Register a state and its textures under a string key
   */
  void addState(
    const std::string& state,
    ComponentTextures textures
  );

  /*!
   *  @brief Activate textures registered under a string key
   */
  void applyStateTextures(const std::string& state);

  std::unordered_map<std::string, ComponentTextures> m_textures;
  std::optional<sf::Sprite> m_templateSprite;
  std::optional<sf::Sprite> m_labelSprite;

private:
  std::string m_name;
  sf::Vector2f m_position;
  sf::Vector2f m_size;
  Callback m_callback;
  UIWindow& m_window;
  std::string m_activeState;
};