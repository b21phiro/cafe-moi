#ifndef CAFEMOI_SPRITE_H
#define CAFEMOI_SPRITE_H

#include <SFML/Graphics/Sprite.hpp>

struct sprite
{

    sf::Sprite s;

    explicit sprite(sf::Sprite&& s);

};

#endif
