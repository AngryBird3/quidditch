#pragma once
#include "shape.h"
namespace quidditch
{

class Scene
{
public:
    Scene(std::shared_ptr<sf::RenderWindow> window) : window_(window) {}

    ~Scene() = default;

    // Add methods to manipulate the scene, e.g., add shapes, render, etc.
    void Update(std::unique_ptr<Shape> shape)
    {
        shapes_.push_back(std::move(shape));
    }

    void Draw()
    {
        for (const auto& shape : shapes_)
        {
            window_->draw(*shape, states_);
        }
    }
private:
    std::shared_ptr<sf::RenderWindow> window_{};
    std::vector<std::unique_ptr<Shape>> shapes_{}; // Store shapes in the scene
    sf::RenderStates states_{}; // Render states for draw
};

} // namespace quidditch