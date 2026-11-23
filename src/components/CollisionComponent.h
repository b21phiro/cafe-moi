#ifndef CAFEMOI_COLLISION_COMPONENT_H
#define CAFEMOI_COLLISION_COMPONENT_H

#include <SFML/Graphics/RectangleShape.hpp>

struct CollisionComponent
{

    sf::RectangleShape helper;
    bool showRectHelper;
    bool isBeingCollidedWithNow;

    sf::FloatRect bounds;
    sf::Vector2f origin;

    explicit CollisionComponent(sf::FloatRect bounds = sf::FloatRect());

    void showHelper();

    void hideHelper();

    void toggleHelper();

    void setPosition(const sf::Vector2f& position);

    void setIsBeingCollidedWithNow(bool toState);

};

#endif
