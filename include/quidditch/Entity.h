#pragma once

#include <SFML/Graphics.hpp>

namespace quidditch
{
/// Abstract base class for all entities in the scene
class Entity : public sf::Drawable
{
public:
    /// \brief Draw the entity to the given render target
    /// \param target Render target to draw to
    /// \param states Render states to use for drawing
    void Draw(sf::RenderTarget& target, sf::RenderStates states) const override = 0;

    /// \brief Check if the entity contains a given point
    /// \param point Point to check
    /// \return True if the point is inside the entity, false otherwise
    virtual bool Contains(const Point& point) const = 0;

    virtual void SetPosition(const Point& newPosition) = 0;
};
}