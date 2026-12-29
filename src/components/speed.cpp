#include "components/speed.h"

speed::speed()
    : previous_value({ 0, 0 })
    , current_value({ 0, 0 })
{
}

speed::speed(const sf::Vector2i initial_value)
    : previous_value(initial_value)
    , current_value(initial_value)
{
}

void speed::set_x(const int val)
{
    previous_value.x = current_value.x;
    current_value.x = val;
}

void speed::set_y(const int val)
{
    previous_value.y = current_value.y;
    current_value.y = val;
}


void speed::stop()
{
    previous_value = current_value;
    current_value = sf::Vector2i(0, 0);
}