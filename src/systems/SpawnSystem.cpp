#include "SpawnSystem.h"
#include "../ComponentManager.h"
#include "../EntityManager.h"
#include "../building/Building.h"

SpawnSystem::SpawnSystem()
    : m_isFirstTick(true)
{}

void SpawnSystem::process(Building& building, EntityManager& entities, ComponentManager& components)
{
    if (!m_isFirstTick) return;
    for (const auto& entity : entities.getAll())
    {
        if (!components.has<TagComponent>(entity) ||
            components.get<TagComponent>(entity).value != "Player" ||
            !components.has<PositionComponent>(entity)
        ) continue;

        auto& position = components.get<PositionComponent>(entity);
        position.value = building.getCenterPosition();

    }
    m_isFirstTick = false;
}
