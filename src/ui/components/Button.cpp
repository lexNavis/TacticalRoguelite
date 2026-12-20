#include "Button.hpp"
#include <utility>
#include <stdexcept>

Button::Button(
	std::string newName,
	std::filesystem::path templatePath,
	std::filesystem::path labelPath,
	sf::Vector2f newPosition,
	sf::Vector2f newSize
) :
	UIComponent(
		std::move(newName),
		std::move(templatePath),
		std::move(labelPath),
		newPosition,
		newSize
	),
	m_templateSprite(m_templateTexture.common),
	m_labelSprite(m_labelTexture.common)
{
	const auto loadTexture = [](sf::Texture& texture,
		const std::filesystem::path& path)
		{
			if (!texture.loadFromFile(path))
			{
				throw std::runtime_error(
					"Failed to load texture: " + path.string()
				);
			}
		};
	/* Initialize template textures from file */
	loadTexture(m_templateTexture.common, getTemplatePath() / "common.png");
	loadTexture(m_templateTexture.hovered, getTemplatePath() / "hovered.png");
	loadTexture(m_templateTexture.pressed, getTemplatePath() / "pressed.png");
	/* Initialize label textures from file */
	loadTexture(m_labelTexture.common, getLabelPath() / "common.png");
	loadTexture(m_labelTexture.hovered, getLabelPath() / "hovered.png");
	loadTexture(m_labelTexture.pressed, getLabelPath() / "pressed.png");

	/* Use image size */
	const sf::Vector2u textureSize = m_templateTexture.common.getSize();

	setSize({
		static_cast<float>(textureSize.x),
		static_cast<float>(textureSize.y)
		});

	/* Update sprites */
	m_templateSprite.setTexture(m_templateTexture.common, true);
	m_labelSprite.setTexture(m_labelTexture.common, true);

	setPosition(newPosition);
}

void Button::setPosition(sf::Vector2f newPosition)
{
	UIComponent::setPosition(newPosition);
	m_templateSprite.setPosition(newPosition);
	m_labelSprite.setPosition(newPosition);
}

void Button::setActiveState(const std::string& newState)
{
	UIComponent::setActiveState(newState);
	if (newState == "common") {
		m_templateSprite.setTexture(m_templateTexture.common);
		m_labelSprite.setTexture(m_labelTexture.common);
	}
	else if (newState == "hovered") {
		m_templateSprite.setTexture(m_templateTexture.hovered);
		m_labelSprite.setTexture(m_labelTexture.hovered);
	}
	else if (newState == "pressed") {
		m_templateSprite.setTexture(m_templateTexture.pressed);
		m_labelSprite.setTexture(m_labelTexture.pressed);
	}
}

void Button::setSize(sf::Vector2f newSize)
{
	UIComponent::setSize(newSize);

	const auto textureSize = m_templateTexture.common.getSize();

	if (textureSize.x == 0 || textureSize.y == 0)
	{
		throw std::runtime_error(
			"Button: cannot scale sprites using an empty texture"
		);
	}

	const sf::Vector2f scale(
		newSize.x / static_cast<float>(textureSize.x),
		newSize.y / static_cast<float>(textureSize.y)
	);

	m_templateSprite.setScale(scale);
	m_labelSprite.setScale(scale);
}

sf::FloatRect Button::getBounds() const
{
	return m_templateSprite.getGlobalBounds();
}

void Button::render(sf::RenderTarget& target) const
{
	target.draw(m_templateSprite);
	target.draw(m_labelSprite);
}
