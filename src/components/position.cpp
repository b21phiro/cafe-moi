#include "components/position.h"

position::position()
    : world_position(sf::Vector2f(0, 0))
{
}

position::position(const sf::Vector2f world_position)
    : world_position(world_position)
{
}

void position::set_world_position(sf::Vector2f xy)
{
    set_world_position_x(xy.x);
    set_world_position_y(xy.y);
}

void position::set_world_position_x(float x)
{
    world_position.x = x;
}

void position::set_world_position_y(float y)
{
    world_position.y = y;
}

void position::move_world_position(sf::Vector2f xy)
{
    move_world_position_x(xy.x);
    move_world_position_y(xy.y);
}

void position::move_world_position_x(float x)
{
    world_position.x += x;
}

void position::move_world_position_y(float y)
{
    world_position.y += y;
}
