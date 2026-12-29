#include "UIComponent.hpp"

class Widget : public UIComponent {
public:
  Widget(
    UIWindow& window,
    std::string newName,
    sf::Vector2f newPosition = { 0.f, 0.f },
    sf::Vector2f newSize = { 400.f, 400.f }
  );

  ~Widget() = default;
  /*!
   *  @brief Return component global bounds
   */
  virtual sf::FloatRect getBounds() const;

  /*!
   *  @brief Draws component
   */
  virtual void render(sf::RenderTarget& target) const;
};