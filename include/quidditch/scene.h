#pragma once
#include <iostream>

#include "Entity.h"
namespace quidditch
{

class Scene
{
public:
    Scene(std::shared_ptr<sf::RenderWindow> window) : window_(window) {}

    ~Scene() = default;

    // Add methods to manipulate the scene, e.g., add shapes, render, etc.
    void Update(std::unique_ptr<Entity> shape)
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

    void MouseMove(const Point& newPosition)
    {
        std::cout << "[DHARA_DEBUG] Mouse moved to (" << newPosition.x << ", " << newPosition.y << ")\n";
        for (const auto& shape  : shapes_)
        {
            if (shape->Contains(newPosition))
            {
                std::cout << "Mouse is over a shape at (" << newPosition.x << ", " << newPosition.y << ")\n";
                shape->SetPosition(newPosition);
            }
        }
    }
private:
    std::shared_ptr<sf::RenderWindow> window_{};
    std::vector<std::unique_ptr<Entity>> shapes_{}; // Store shapes in the scene
    sf::RenderStates states_{}; // Render states for draw
};

} // namespace quidditch