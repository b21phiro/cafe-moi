#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include "RenderSystem.h"
#include "../ComponentManager.h"
#include "../EntityManager.h"
#include "../building/Building.h"
#include "../components/SpriteComponent.h"
#include "../components/AnimatedSpriteComponent.h"

RenderSystem::RenderSystem() = default;

void RenderSystem::process(
    sf::RenderWindow& window,
    EntityManager& entities,
    ComponentManager& components,
    Building& building
)
{

    std::vector<sf::Sprite> sprites{};
    std::vector<sf::RectangleShape*> helpers{};

    for (const Entity entity : entities.getAll())
    {
        if (components.has<SpriteComponent>(entity))
        {
            auto& sprite = components.get<SpriteComponent>(entity);
            if (components.has<PositionComponent>(entity))
            {
                const auto& position = components.get<PositionComponent>(entity);
                sprite.sprite->setPosition(position.value);
            }
            sprites.push_back(*sprite.sprite);
        }
        if (components.has<AnimatedSpriteComponent>(entity))
        {
            auto& sprite = components.get<AnimatedSpriteComponent>(entity);
            if (components.has<PositionComponent>(entity))
            {
                const auto& position = components.get<PositionComponent>(entity);
                sprite.sprite->setPosition(position.value);
            }
            sprites.push_back(*sprite.sprite);
        }
        if (components.has<CollisionComponent>(entity))
        {
            if (auto& collision = components.get<CollisionComponent>(entity); collision.showRectHelper == true)
            {
                helpers.push_back(&collision.helper);
            }
        }
    }

    for (Floor& tile : building.getFloors())
    {
        window.draw(tile.material.sprite, &tile.material.shader);
    }

    for (Wall& wall : building.getWalls())
    {
        window.draw(wall.material.sprite, &wall.material.shader);
        if (!wall.showRectHelper) continue;
        helpers.push_back(&wall.helper);
    }

    for (sf::Sprite& sprite : sprites)
    {
        window.draw(sprite);
    }

    for (Border& border : building.getBorders())
    {
        window.draw(border.sprite);
        if (!border.showRectHelper) continue;
        helpers.push_back(&border.helper);

    }

    for (const sf::RectangleShape* helper : helpers)
    {
        window.draw(*helper);
    }

}

void RenderSystem::updateAnimations(EntityManager& entities, ComponentManager& components, const sf::Time& delta)
{
    for (const Entity entity : entities.getAll())
    {
        if (!components.has<AnimatedSpriteComponent>(entity)) continue;
        auto& sprite = components.get<AnimatedSpriteComponent>(entity);
        sprite.update(delta);
    }
}
