#ifndef CAFEMOI_SPEED_H
#define CAFEMOI_SPEED_H

#include <SFML/System/Vector2.hpp>

struct speed
{

    sf::Vector2i previous_value;
    sf::Vector2i current_value;

    speed();

    explicit speed(sf::Vector2i initial_value);

    void set_x(int val);
    void set_y(int val);

    void stop();

};

#endif
