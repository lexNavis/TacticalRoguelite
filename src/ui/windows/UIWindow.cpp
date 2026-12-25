#include "UIWindow.hpp"
#include "ui/UIScreen.hpp"
#include <utility>

UIWindow::UIWindow(UIScreen& screen, std::string name, sf::Vector2f size)
	: m_screen(screen), m_size(size), m_name(std::move(name))
{}

void UIWindow::handleEvent(
  const sf::Event& event,
  const sf::RenderWindow& screen
)
{
  /* Handle the beginning of a mouse click. */
  if (event.is<sf::Event::MouseButtonPressed>())
  {
    const auto* mouseEvent =
      event.getIf<sf::Event::MouseButtonPressed>();

    if (mouseEvent->button != sf::Mouse::Button::Left) {
      return;
    }

    setIsMousePressed(true);

    const sf::Vector2f mousePosition =
      screen.mapPixelToCoords(mouseEvent->position);

    UIComponent* component = getEventComponent(mousePosition);
    setActiveComponent(component);

    if (component) {
      component->handleEvent({
          UIEventType::PointerPress,
          mouseEvent->button,
          mousePosition
        });
    }
  }

  /* Handle the end of a mouse click. */
  /* Handle the end of a mouse click. */
  else if (event.is<sf::Event::MouseButtonReleased>())
  {
    const auto* mouseEvent =
      event.getIf<sf::Event::MouseButtonReleased>();

    if (mouseEvent->button != sf::Mouse::Button::Left) {
      return;
    }

    const sf::Vector2f mousePosition =
      screen.mapPixelToCoords(mouseEvent->position);

    UIComponent* component = getEventComponent(mousePosition);
    UIComponent* pressedComponent = getActiveComponent();

    if (pressedComponent) {
      pressedComponent->handleEvent({
          UIEventType::PointerRelease,
          mouseEvent->button,
          mousePosition
        });

      /*
       * The event handler may trigger an action that closes this window.
       */
      if (m_screen.getActiveWindow() != this) {
        return;
      }
    }

    if (component && component == pressedComponent) {
      component->handleEvent({
          UIEventType::PointerClick,
          mouseEvent->button,
          mousePosition
        });

      /*
       * The click callback may close this window.
       */
      if (m_screen.getActiveWindow() != this) {
        return;
      }
    }

    if (component) {
      setActiveComponent(component);

      component->handleEvent({
          UIEventType::PointerEnter,
          std::nullopt,
          mousePosition
        });
    }
    else {
      setActiveComponent(nullptr);
    }

    setIsMousePressed(false);
  }

  /* Handle mouse movement. */
  else if (event.is<sf::Event::MouseMoved>())
  {
    const auto* mouseEvent =
      event.getIf<sf::Event::MouseMoved>();

    if (mouseIsPressed()) {
      return;
    }

    const sf::Vector2f mousePosition =
      screen.mapPixelToCoords(mouseEvent->position);

    UIComponent* component = getEventComponent(mousePosition);
    UIComponent* previousComponent = getActiveComponent();

    if (component != previousComponent) {
      if (previousComponent) {
        previousComponent->handleEvent({
            UIEventType::PointerLeave,
            std::nullopt,
            mousePosition
          });
      }

      setActiveComponent(component);

      if (component) {
        component->handleEvent({
            UIEventType::PointerEnter,
            std::nullopt,
            mousePosition
          });
      }
    }

    if (component) {
      component->handleEvent({
          UIEventType::PointerMove,
          std::nullopt,
          mousePosition
        });
    }
  }
}

void UIWindow::update()
{
}

void UIWindow::render(sf::RenderTarget& target)
{
	/* Draw the background first. */
	target.draw(*m_backgroundSprite);

	/* Draw all menu components above the background. */
	for (const auto& component : getComponents()) {
		component->render(target);
	}
}

const std::string& UIWindow::getName() const
{
	return m_name;
}

void UIWindow::setName(std::string newName)
{
	m_name = std::move(newName);
}

sf::Vector2f UIWindow::getSize() const
{
	return m_size;
}

void UIWindow::setSize(sf::Vector2f newSize)
{
	m_size = newSize;
}

UIComponent* UIWindow::getActiveComponent() const
{
	return m_activeComponent;
}

void UIWindow::setActiveComponent(UIComponent* component)
{
	UIComponent* oldComponent = getActiveComponent();

	/* Avoid unnecessary state changes. */
	if (oldComponent == component) {
		return;
	}

	/* Reset the previous component. */
	if (oldComponent) {
		oldComponent->setActiveState("common");
	}

	m_activeComponent = component;
}

bool UIWindow::mouseIsPressed() const 
{ 
	return m_isMousePressed; 
}

void UIWindow::setIsMousePressed(bool isMousePressed)
{
	m_isMousePressed = isMousePressed; 
}

UIComponent* UIWindow::getEventComponent(sf::Vector2f mousePos)
{
	for (const auto& component : getComponents()) {
		if (component->getBounds().contains(mousePos)) {
			return component.get();
		}
	}

	return nullptr;
}

const std::vector<std::unique_ptr<UIComponent>>& UIWindow::getComponents() const {
	return m_components;
}
void UIWindow::addComponent(std::unique_ptr<UIComponent> component) {
	if (!component) {
		throw std::invalid_argument("Cannot add a null UI component");
	}
	m_components.push_back(std::move(component));
}

void UIWindow::clearAllComponents() {
	m_activeComponent = nullptr;
	m_isMousePressed = false;
	m_components.clear();
}

UIComponent* UIWindow::findComponent(const std::string& name) {
	for (const auto& component : m_components) {
		if (component->getName() == name) {
			return component.get();
		}
	}
	return nullptr;
}

void UIWindow::loadBackground(const std::filesystem::path& path)
{
	if (!m_backgroundTexture.loadFromFile(path)) {
		throw std::runtime_error(
			"UIWindow: failed to load background: " + path.string()
		);
	}

	m_backgroundSprite.emplace(m_backgroundTexture);

	const sf::Vector2u textureSize = m_backgroundTexture.getSize();

	m_backgroundSprite->setScale({
			m_size.x / static_cast<float>(textureSize.x),
			m_size.y / static_cast<float>(textureSize.y)
		});
}

UIScreen& UIWindow::getScreen()
{
  return m_screen;
}

