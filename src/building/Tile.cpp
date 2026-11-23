#include "Tile.h"

Tile::Tile(sf::Vector2i position)
    : position({ position.x * width, position.y * height })
{}