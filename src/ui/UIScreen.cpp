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
	, screen(sf::VideoMode({ width, height }), name)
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
	if (windows.empty())
		return;

	windows.pop();
}

void UIScreen::handleEvents()
{
	while (const std::optional event = screen.pollEvent()) {
		if (event->is<sf::Event::Closed>()) {
			screen.close();
		}

		if (getActiveWindow()) {
			getActiveWindow()->handleEvent(*event, screen);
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
