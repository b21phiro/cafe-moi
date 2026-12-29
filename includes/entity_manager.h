
#ifndef CAFEMOI_ENTITY_MANAGER_H
#define CAFEMOI_ENTITY_MANAGER_H

#include <vector>

using entity = int;

class entity_manager
{
public:

    entity_manager();

    [[nodiscard]] entity create_new_entity();

    void add_entity(entity id);
    void kill_entity(entity id);

    void update();

    std::vector<entity>& get_active_entities();

private:

    int m_next_entity_id;

    // Queues.
    std::vector<entity> m_entities_to_add_queue;
    std::vector<entity> m_entities_to_remove_queue;

    std::vector<entity> m_active_entities;
    bool is_active_entity(entity id);

    std::vector<entity> m_dead_entities;
    bool is_dead_entity(entity id);

};

#endif