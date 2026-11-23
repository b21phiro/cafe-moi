#ifndef CAFEMOI_POSITION_COMPONENT_H
#define CAFEMOI_POSITION_COMPONENT_H
#include "SFML/System/Vector2.hpp"

struct PositionComponent
{
    sf::Vector2f value;

    explicit PositionComponent(sf::Vector2f value = sf::Vector2f(0.f, 0.f));

};

#endif
