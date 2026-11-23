#include "CollisionSystem.h"

CollisionSystem::CollisionSystem() = default;

void CollisionSystem::process(Building& building, EntityManager& entities, ComponentManager& components)
{

    for (const auto& entity : entities.getAll())
    {
        if (!components.has<CollisionComponent>(entity) ||
            !components.has<PositionComponent>(entity) ||
            !components.has<SpeedComponent>(entity)) continue;

        auto& collision = components.get<CollisionComponent>(entity);
        auto& position = components.get<PositionComponent>(entity);
        collision.setPosition(position.value);
        collision.setIsBeingCollidedWithNow(false);

        for (auto& wall : building.getWalls())
        {
            wall.setIsBeingCollidedWithNow(false);
            if (checkCollision(collision, wall))
            {
                handleCollision(collision, position, wall);
            }
        }

        for (auto& border : building.getBorders())
        {
            border.setIsBeingCollidedWithNow(false);
            if (checkCollision(collision, border))
            {
                handleCollision(collision, position, border);
            }
        }

    }

}

bool CollisionSystem::checkCollision(CollisionComponent& a, CollisionComponent& b)
{
    auto& aBox = a.bounds;
    float aLeft = aBox.position.x;
    float aTop = aBox.position.y;
    float aRight = aLeft + aBox.size.x;
    float aBottom = aTop + aBox.size.y;

    auto& bBox = b.bounds;
    float bLeft = bBox.position.x;
    float bTop = bBox.position.y;
    float bRight = bLeft + bBox.size.x;
    float bBottom = bTop + bBox.size.y;

    return (aLeft < bRight && aRight > bLeft && aTop < bBottom && aBottom > bTop);

}

void CollisionSystem::input(InputManager& input, EntityManager& entities, ComponentManager& components, Building& building)
{
    if (input.wasKeyJustReleased(sf::Keyboard::Key::F2))
    {
        for (const auto& entity : entities.getAll())
        {
            if (!components.has<CollisionComponent>(entity)) continue;
            components.get<CollisionComponent>(entity).toggleHelper();
        }
        for (auto& wall : building.getWalls())
        {
            wall.toggleHelper();
        }

        for (auto& border : building.getBorders())
        {
            border.toggleHelper();
        }
    }
}

void CollisionSystem::handleCollision(
    CollisionComponent &aCollision,
    PositionComponent &aPosition,
    CollisionComponent &bCollision)
{
    aCollision.setIsBeingCollidedWithNow(true);
    bCollision.setIsBeingCollidedWithNow(true);

    const auto& aBox = aCollision.bounds;
    const auto& bBox = bCollision.bounds;

    float aLeft   = aBox.position.x;
    float aRight  = aLeft + aBox.size.x;
    float aTop    = aBox.position.y;
    float aBottom = aTop + aBox.size.y;

    float bLeft   = bBox.position.x;
    float bRight  = bLeft + bBox.size.x;
    float bTop    = bBox.position.y;
    float bBottom = bTop + bBox.size.y;

    float overlapX = std::min(aRight, bRight) -
                     std::max(aLeft, bLeft);

    float overlapY = std::min(aBottom, bBottom) -
                     std::max(aTop, bTop);

    if (overlapX <= 0 || overlapY <= 0)
        return;

    if (overlapX < overlapY)
    {
        // Resolve horizontally
        if (aLeft < bLeft)
            aPosition.value.x -= overlapX;
        else
            aPosition.value.x += overlapX;
    }
    else
    {
        // Resolve vertically
        if (aTop < bTop)
            aPosition.value.y -= overlapY;
        else
            aPosition.value.y += overlapY;
    }
}
