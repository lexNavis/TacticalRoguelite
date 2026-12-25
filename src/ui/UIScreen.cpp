#include "UIScreen.hpp"
#include "ui/windows/UIWindow.hpp"
#include "ui/loaders/UIConfigLoader.hpp"
#include "factories/UIWindowFactory.hpp"

#include <optional>
#include <utility>

UIScreen::UIScreen(
	const std::string& name,
	unsigned int width,
	unsigned int height,
	const UIConfigLoader& configLoader
)
	: m_configLoader(configLoader)
	, screen(sf::VideoMode::getDesktopMode(), name, sf::State::Fullscreen)
{
}

UIScreen::~UIScreen() = default;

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

void UIScreen::requestExit()
{
	m_exitRequested = true;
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

void UIScreen::openWindow(const std::string& windowName)
{
	const WindowConfig& config =
		m_configLoader.getWindowConfig(windowName);

	auto window = UIWindowFactory::create(*this, config);

	openWindow(std::move(window));
}

void UIScreen::closeActiveWindow()
{
	if (!windows.empty()) {
		m_closeActiveWindowRequested = true;
	}
}

void UIScreen::handleEvents()
{
	while (const std::optional event = screen.pollEvent()) {
		if (event->is<sf::Event::Closed>()) {
			screen.close();
			continue;
		}

		if (UIWindow* activeWindow = getActiveWindow()) {
			activeWindow->handleEvent(*event, screen);
		}

		/*
		 * Process the window close request after event handling.
		 */
		if (m_closeActiveWindowRequested) {
			m_closeActiveWindowRequested = false;

			if (!windows.empty()) {
				windows.pop();
			}
		}
		if (m_exitRequested) {
			screen.close();
			return;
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
