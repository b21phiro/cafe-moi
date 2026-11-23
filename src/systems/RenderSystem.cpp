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
    }

    for (Floor& tile : building.getFloors())
    {
        window.draw(tile.material.sprite, &tile.material.shader);
    }

    for (Wall& tile : building.getWalls())
    {
        window.draw(tile.material.sprite, &tile.material.shader);
    }

    for (sf::Sprite& sprite : sprites)
    {
        window.draw(sprite);
    }

    for (Border& tile : building.getBorders())
    {
        window.draw(tile.sprite);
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
