#pragma once
#include <stack>
#include <memory>
#include <string>
#include <filesystem>
#include "SFML/Graphics.hpp"

class UIWindow;
class UIConfigLoader;

class UIScreen {
private:
	sf::RenderWindow screen;						///< @brief Application window
	std::stack<std::unique_ptr<UIWindow>> windows;	///< @brief All active subwindows
	const UIConfigLoader& m_configLoader;
	bool m_closeActiveWindowRequested = false;
	bool m_exitRequested = false;
public:
	/*!
	 * @brief Constrictor for UIScreen class. Creates
     * main <name> <height>x<width> application screen.
	 * @param name Application name
	 * @param width Screen width
	 * @param height Screen height
   * @param configLoader Config loader
	 */
	UIScreen(
		const std::string& name,
		unsigned int width,
		unsigned int height,
		const UIConfigLoader& configLoader
	);
	~UIScreen();
	/*!
	 *  @brief Returns application screen
	 */
	const sf::RenderWindow& getWindow();
	/*!
	 *  @brief Returns active window.
	 */
	UIWindow* getActiveWindow() const;
	/*!
	 *  @brief Opens new window.
     *  @param newWindow New window
	 */
	void openWindow(std::unique_ptr<UIWindow> newWindow);
	void openWindow(const std::string& windowName);
	/*!
	 *  @brief Closes active window.
	 */
	void closeActiveWindow();
	void run();
	/*
	 * @brief Requests application termination.
	 */
	void requestExit();
private:
	/*!
	 *  @brief Modifies window based on activities
	 */
	void handleEvents();
	/*!
	 *  @brief Updates scene info
	 */
	void update();
	/*!
	 *  @brief Draws the scene
	 */
	void render();
};