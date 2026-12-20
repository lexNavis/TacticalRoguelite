#pragma once
#include <string>
#include <utility>
#include <SFML/Graphics.hpp>

class UIWindow {
public:
    struct Size {
        unsigned int width;
        unsigned int height;
    };

    UIWindow(std::string name, Size size)
        : size(size), name(std::move(name)) {}
    virtual ~UIWindow() = default;

    virtual void handleEvent(const sf::Event& event) = 0;
    virtual void update() = 0;
    virtual void render(sf::RenderTarget& target) = 0;
    /*!
     *  @brief Returns background path
     */
    static const std::filesystem::path& getBackgroundPath() { return backgroundPath; }

    const std::string& getName() const { return name; }
    void setName(std::string newName) { name = std::move(newName); }

    Size getSize() const { return size; }
    void setSize(Size newSize) { size = newSize; }

private:
    inline static const std::filesystem::path backgroundPath = "assets/textures/backgrounds";
    Size size;
    std::string name;
};