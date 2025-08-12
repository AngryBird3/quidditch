#pragma once

#include "shape.h"
#include <SFML/Graphics.hpp>

namespace quidditch {
/**
 * Line class representing a line shape in 2D space.
 */
class Line : public Shape
{
public:
    Line(Point start, Point end)
        : start_(start)
        , end_(end)
        , line_(sf::PrimitiveType::Lines, 2)
    {
        line_[0] = {sf::Vector2f(start_.x, start_.y), sf::Color::Green};
        line_[1] = {sf::Vector2f(end_.x, end_.y), sf::Color::Green};
    }

    void draw(sf::RenderTarget& target, sf::RenderStates states) const override
    {
        target.draw(line_, states);
    }
private:
    Point start_;
    Point end_;

    sf::VertexArray line_{};
};
}