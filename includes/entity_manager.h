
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

private:

    int m_next_entity_id;

    std::vector<entity> m_created_entities;
    std::vector<entity> m_active_entities;

};

#endif