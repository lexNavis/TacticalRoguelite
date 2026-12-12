#include "Game.hpp"
#include <optional>

Game::Game(const std::string& name, unsigned int width, unsigned int height)
	: window(sf::VideoMode({ width, height }), name)
{
}

void Game::run() {
	/* Main game loop.
	 * While window is open, game is running */
	while (window.isOpen()) {
		/* Handle events */
		while (const std::optional event = window.pollEvent()) {
			/* Handle window close */
			if (event->is<sf::Event::Closed>()) {
				window.close();
			}
		}
		/* Hide last frame */
		window.clear();
		/* Show new frame */
		window.display();
	}
}