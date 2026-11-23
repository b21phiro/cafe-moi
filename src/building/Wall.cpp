#include "Wall.h"

Wall::Wall(Material&& material, sf::Vector2i position)
    : Tile(position)
    , CollisionComponent(sf::FloatRect({ static_cast<float>(position.x * width), static_cast<float>(position.y * height) }, { width, height }))
    , material(std::move(material))
{
    this->material.sprite.setPosition(sf::Vector2f(this->position));
}
