#pragma once

#include <iostream>
#include "shape.h"
#include "common_types.h"

namespace quidditch
{

class Circle : public Shape
{
public:
    Circle(Point center, int radius)
        : center_(center), radius_(radius)
        {
        circle_.setRadius(static_cast<float>(radius));
        circle_.setPosition({static_cast<float>(center.x), static_cast<float>(center.y)});
        circle_.setFillColor(sf::Color::Cyan);
        }

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override
    {
        target.draw(circle_, states);
    }
private:
    Point center_;
    int radius_;
    sf::CircleShape circle_;
};

}