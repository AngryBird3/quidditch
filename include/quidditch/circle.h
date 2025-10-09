#pragma once

#include <iostream>
#include "Entity.h"

#include "common_types.h"

namespace quidditch
{

class Circle : public Entity
{
public:
    Circle(Point center, int radius)
        : center_(center), radius_(radius)
        {
        circle_.setRadius(static_cast<float>(radius));
        circle_.setPosition({static_cast<float>(center.x), static_cast<float>(center.y)});
        circle_.setFillColor(sf::Color::Cyan);
        }

    void Draw(sf::RenderTarget& target, sf::RenderStates states) const override
    {
        target.draw(circle_, states);
    }

    bool Contains(const Point& point) const override
    {
        float dx = point.x - center_.x;
        float dy = point.y - center_.y;
        auto res = (dx * dx + dy * dy) <= (radius_ * radius_);
        std::cout << "[DHARA_DEBUG: CIRCLE Contains] Checking if point (" << point.x << ", " << point.y << ") "
                                            "is inside circle centered at (" << center_.x << ", " << center_.y
                                            << ") with radius " << radius_ << ": " << res << "\n";
        return res;
    }

    void SetPosition(const Point& newPosition) override
    {
        center_ = newPosition;
        circle_.setPosition({static_cast<float>(center_.x), static_cast<float>(center_.y)});
        std::cout << "[DHARA_DEBUG: CIRCLE SetPosition] Circle moved to (" << center_.x << ", " << center_.y << ")\n";
    }
private:
    Point center_;
    int radius_;
    sf::CircleShape circle_;
};

}