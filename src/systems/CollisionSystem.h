#ifndef CAFEMOI_COLLISION_SYSTEM_H
#define CAFEMOI_COLLISION_SYSTEM_H

#include "../building/Building.h"
#include "../ComponentManager.h"
#include "../EntityManager.h"
#include "../InputManager.h"

class CollisionSystem
{

    bool checkCollision(CollisionComponent& a, CollisionComponent& b);

    void handleCollision(CollisionComponent& aCollision, PositionComponent& aPosition, CollisionComponent& bCollision);

public:

    CollisionSystem();

    void input(InputManager& input, EntityManager& entities, ComponentManager& components, Building& building);

    void process(Building& building, EntityManager& entities, ComponentManager& components);

};


#endif
