#include "entity_manager.h"

entity_manager::entity_manager()
    : m_next_entity_id(0)
{
}

entity entity_manager::create_new_entity()
{
    return m_next_entity_id++;
}

void entity_manager::add_entity(const entity id)
{
    if (std::find(m_entities_to_add_queue.begin(), m_entities_to_add_queue.end(), id)
        == m_entities_to_add_queue.end())
    {
        m_entities_to_add_queue.push_back(id);
    }
}

bool entity_manager::is_active_entity(const entity id)
{
    return std::find(m_active_entities.begin(), m_active_entities.end(), id)
        != m_active_entities.end();
}

void entity_manager::kill_entity(const entity id)
{

    if (!is_active_entity(id))
    {
        return;
    }

    if (std::find(m_entities_to_remove_queue.begin(), m_entities_to_remove_queue.end(), id)
        == m_entities_to_remove_queue.end())
    {
        m_entities_to_remove_queue.push_back(id);
    }
}

bool entity_manager::is_dead_entity(entity id)
{
    return std::find(m_entities_to_remove_queue.begin(), m_entities_to_remove_queue.end(), id)
        != m_entities_to_remove_queue.end();
}

void entity_manager::update()
{

    for (auto& entity : m_dead_entities)
    {
        auto it = std::find(m_active_entities.begin(), m_active_entities.end(), entity);
        if (it == m_active_entities.end()) continue;
        m_active_entities.erase(it);
    }
    m_dead_entities.clear();

    for (auto& entity : m_entities_to_add_queue)
    {
        if (is_active_entity(entity)) continue;
        m_active_entities.push_back(entity);
    }
    m_entities_to_add_queue.clear();

    for (auto& entity : m_entities_to_remove_queue)
    {
        if (!is_active_entity(entity)) continue;
        m_dead_entities.push_back(entity);
    }
    m_entities_to_remove_queue.clear();

}

std::vector<entity>& entity_manager::get_active_entities()
{
    return m_active_entities;
}
