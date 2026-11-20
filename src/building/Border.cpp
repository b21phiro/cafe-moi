#include "Border.h"

Border::Border(sf::Sprite&& sprite, const sf::Vector2i position)
    : Tile(position)
    , sprite(std::move(sprite))
{
    this->sprite.setPosition(sf::Vector2f(this->position));
}
