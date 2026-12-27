#include "entity_manager.h"

#include <iostream>

entity_manager::entity_manager()
    : m_next_entity_id(0)
{
}

entity entity_manager::create_new_entity()
{
    const entity entity_id = m_next_entity_id++;
    m_created_entities.push_back(entity_id);
    return entity_id;
}

void entity_manager::add_entity(const entity id)
{
    // Find in created entities list.
    auto created_entity = std::find(m_created_entities.begin(), m_created_entities.end(), id);

    // Entity not created yet.
    if (created_entity == m_created_entities.end())
    {
        std::cerr << "[ entity_manager::add_entity() ] failed to add entity because it has not been created yet\n";
        return;
    }

    // Add to active list
    m_active_entities.push_back(*created_entity);

    // Remove from created entity list.
    m_created_entities.erase(m_created_entities.begin(), created_entity);

}
