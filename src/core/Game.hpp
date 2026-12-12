#pragma once
#include <string>
#include "SFML/Graphics.hpp"

/**
 * @brief Main game class
 */
class Game {
private:
	sf::RenderWindow window;	///< @brief Main game window
public:
	/*!
	 * @brief Constrictor for Game class
	 * @param name Main window name
  	 * @param width Window width
     * @param height Window height
	 */
	Game(const std::string& name, unsigned int width, unsigned int height);
	~Game() = default;
	/*!
	 *  @brief Returns main game window
	 */
	const sf::RenderWindow& getWindow() { return window; }
	/**
	 *	@brief Starts game session
	 */
	void run();
};