#include "UIScreen.hpp"
#include "windows/UIWindow.hpp"
#include "windows/MainMenuWindow.hpp"
#include <optional>
#include <utility>

UIScreen::UIScreen(const std::string& name, unsigned int width, unsigned int height)
	: screen(sf::VideoMode({ width, height }), name)
{
	/* Open first window - Main Menu */
	openWindow(std::make_unique<MainMenuWindow>(
		"Main Menu",
		UIWindow::Size{ width, height }
	));
}

UIScreen::~UIScreen() 
{
}

void UIScreen::run() 
{
	/* Main application loop.
	 * While window is open, app is running */
	while (screen.isOpen()) {
		handleEvents();
		update();
		render();
	}
}

const sf::RenderWindow& UIScreen::getWindow() 
{ 
	return screen; 
}

UIWindow* UIScreen::getActiveWindow() const
{
	if (windows.empty())
		return nullptr;

	return windows.top().get();
}

void UIScreen::openWindow(std::unique_ptr<UIWindow> newWindow)
{
	windows.push(std::move(newWindow));
}

void UIScreen::closeActiveWindow()
{
	if (windows.empty())
		return;

	windows.pop();
}

void UIScreen::handleEvents()
{
	while (const std::optional event = screen.pollEvent()) {
		/* Handle window close */
		if (event->is<sf::Event::Closed>()) {
			screen.close();
		}
		if (getActiveWindow()) {
			getActiveWindow()->handleEvent(*event);
		}
	}
}

void UIScreen::update()
{

}

void UIScreen::render()
{
	/* Hide last frame */
	screen.clear();
	if (UIWindow* window = getActiveWindow()) {
		window->render(screen);
	}
	/* Show new frame */
	screen.display();
}
