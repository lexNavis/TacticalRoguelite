#include "SFML/Graphics.hpp"
#include <filesystem>
#include <string>
#include "UIComponent.hpp"
/*!
 *  @brief Class for all app's buttons
 */
class Button : public UIComponent {
public:
	/*!
	 *  @brief State textures
	 */
	struct StateTexture {
		sf::Texture common;
		sf::Texture hovered;
		sf::Texture pressed;
	};

	Button(
		std::string newName,
		std::filesystem::path templatePath,
		std::filesystem::path labelPath,
		sf::Vector2f newPosition = { 0.f, 0.f },
		sf::Vector2f newSize = { 400.f, 400.f }
	);
	~Button() = default;
	/*!
	 *  @brief Set component top-left corner
	 */
	virtual void setPosition(sf::Vector2f newPosition);
	/*!
	 *  @brief Set component active state
	 */
	virtual void setActiveState(const std::string& newState);
	/*!
	 *  @brief Set component size
	 */
	virtual void setSize(sf::Vector2f newSize);
	/*!
	 *  @brief Return button global bounds
	 */
	sf::FloatRect getBounds() const;
	/*!
	 *  @brief Draws button
	 */
	void render(sf::RenderTarget& target) const;
private:
	StateTexture	m_templateTexture;							///< @brief Button's template texture
	StateTexture	m_labelTexture;								///< @brief Button's label texture
	sf::Sprite		m_templateSprite;							///< @brief Button's template sprite
	sf::Sprite		m_labelSprite;								///< @brief Button's label sprite

};