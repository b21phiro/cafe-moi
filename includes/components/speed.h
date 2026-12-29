#ifndef CAFEMOI_SPEED_H
#define CAFEMOI_SPEED_H

#include <SFML/System/Vector2.hpp>

struct speed
{

    sf::Vector2i current_value;

    speed();

    explicit speed(sf::Vector2i initial_value);

};

#endif
