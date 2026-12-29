#include "components/speed.h"

speed::speed()
    : current_value({ 0, 0 })
{
}

speed::speed(const sf::Vector2i initial_value)
    : current_value(initial_value)
{
}