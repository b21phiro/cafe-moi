#ifndef CAFEMOI_COMPONENT_MANAGER_H
#define CAFEMOI_COMPONENT_MANAGER_H

#include <map>
#include "entity_manager.h"
#include "components/speed.h"
#include "components/sprite.h"
#include "components/tag.h"

class component_manager
{
public:

    component_manager();

    void register_entity(entity e);
    void remove_entity(entity e);
    bool is_entity_registered(entity e);

    void add_speed(entity e, speed&& c);
    std::vector<std::unique_ptr<speed>>& get_speed();

    void add_tag(entity e, tag&& c);
    std::vector<std::unique_ptr<tag>>& get_tags();

    void add_sprite(entity e, sprite&& c);
    std::vector<std::unique_ptr<sprite>>& get_sprites();

private:

    std::vector<std::unique_ptr<speed>> m_speed_components;
    std::vector<std::unique_ptr<tag>> m_tag_components;
    std::vector<std::unique_ptr<sprite>> m_sprite_components;

    std::map<entity, size_t> m_entity_to_component_map;


};

#endif
