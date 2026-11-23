#include "CollisionComponent.h"

CollisionComponent::CollisionComponent(const sf::FloatRect bounds)
    : showRectHelper(false)
    , isBeingCollidedWithNow(false)
    , bounds(bounds)
    , origin(bounds.position)
{
    helper.setOutlineColor(sf::Color::Yellow);
    helper.setOutlineThickness(1.f);
    helper.setFillColor(sf::Color::Transparent);
    helper.setSize(bounds.size);
    helper.setPosition(bounds.position);
}

void CollisionComponent::showHelper()
{
    showRectHelper = true;
}

void CollisionComponent::hideHelper()
{
    showRectHelper = false;
}

void CollisionComponent::toggleHelper()
{
    if (showRectHelper) showRectHelper = false;
    else showRectHelper = true;
}

void CollisionComponent::setPosition(const sf::Vector2f& position)
{
    bounds.position = position;
    bounds.position += origin;
    helper.setPosition(bounds.position);
}

void CollisionComponent::setIsBeingCollidedWithNow(const bool toState)
{
    isBeingCollidedWithNow = toState;
    if (toState)
    {
        helper.setOutlineColor(sf::Color::Red);
    } else
    {
        helper.setOutlineColor(sf::Color::Yellow);
    }
}