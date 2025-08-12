#pragma once

#include <SFML/Graphics.hpp>

namespace quidditch
{
class Shape : public sf::Drawable
{
public:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override = 0;
};
}