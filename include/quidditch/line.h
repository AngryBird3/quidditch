#pragma once

#include "Entity.h"

#include <SFML/Graphics.hpp>

namespace quidditch {
/**
 * Line class representing a line shape in 2D space.
 */
class Line : public Entity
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

    void Draw(sf::RenderTarget& target, sf::RenderStates states) const override
    {
        target.draw(line_, states);
    }

    bool Contains(const Point& point) const override
    {
        // check collinearity via cross product
        auto AB = end_ - start_;
        auto AP = point - start_;
        auto cross = AB.x * AP.y - AB.y * AP.x;
        if (std::abs(cross) > 1e-6) // Not collinear
            return false;
        return true;
    }

    void SetPosition(const Point& newPosition) override
    {
        auto delta = newPosition - start_;
        start_ = newPosition;
        end_ += delta;
        line_[0].position = sf::Vector2f(start_.x, start_.y);
        line_[1].position = sf::Vector2f(end_.x, end_.y);
    }

private:
    Point start_;
    Point end_;

    sf::VertexArray line_{};
};
}