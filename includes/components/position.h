#ifndef CAFEMOI_POSITION_H
#define CAFEMOI_POSITION_H

#include <SFML/System/Vector2.hpp>

struct position
{

    sf::Vector2f world_position;

    position();

    explicit position(sf::Vector2f world_position);

    void set_world_position(sf::Vector2f xy);
    void set_world_position_x(float x);
    void set_world_position_y(float y);

    void move_world_position(sf::Vector2f xy);
    void move_world_position_x(float x);
    void move_world_position_y(float y);

};

#endif
