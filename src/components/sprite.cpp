#include "components/sprite.h"

sprite::sprite(sf::Sprite&& s)
    : s(std::move(s))
{
}
