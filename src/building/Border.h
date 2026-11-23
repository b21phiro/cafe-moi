#ifndef CAFEMOI_BORDER_H
#define CAFEMOI_BORDER_H

#include "Tile.h"
#include <SFML/Graphics/Sprite.hpp>
#include "../components/CollisionComponent.h"

struct Border : Tile, CollisionComponent
{

    sf::Sprite sprite;

    explicit Border(sf::Sprite&& sprite, sf::Vector2i position);

};

#endif
