#include "Border.h"

Border::Border(sf::Sprite&& sprite, const sf::Vector2i position)
    : Tile(position)
    , CollisionComponent(sf::FloatRect({ static_cast<float>(position.x * width), static_cast<float>(position.y * height) }, { width, height }))
    , sprite(std::move(sprite))
{
    this->sprite.setPosition(sf::Vector2f(this->position));
}
