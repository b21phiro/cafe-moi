#ifndef CAFEMOI_COMPONENT_MANAGER_H
#define CAFEMOI_COMPONENT_MANAGER_H

#include <map>
#include "entity_manager.h"
#include "components/position.h"
#include "components/speed.h"
#include "components/sprite.h"
#include "components/animated_sprite.h"
#include "components/tag.h"

class component_manager
{
public:

    component_manager();

    void register_entity(entity e);
    void remove_entity(entity e);
    bool is_entity_registered(entity e);

    void add_speed(entity e, speed&& c);
    bool has_speed(entity e);
    bool has_speed(e_tag tag);
    std::vector<std::unique_ptr<speed>>& get_speeds();
    std::unique_ptr<speed>& get_speed(entity e);
    std::unique_ptr<speed>& get_speed(e_tag tag);

    void add_tag(entity e, tag&& c);
    std::vector<std::unique_ptr<tag>>& get_tags();

    void add_sprite(entity e, sprite&& c);
    std::vector<std::unique_ptr<sprite>>& get_sprites();

    void add_animated_sprite(entity e, animated_sprite&& c);
    bool has_animated_sprite(entity e);
    bool has_animated_sprite(e_tag tag);
    std::vector<std::unique_ptr<animated_sprite>>& get_animated_sprites();
    std::unique_ptr<animated_sprite>& get_animated_sprite(entity e);
    std::unique_ptr<animated_sprite>& get_animated_sprite(e_tag tag);

    void add_position(entity e, position&& c);
    std::vector<std::unique_ptr<position>>& get_positions();

private:

    std::vector<std::unique_ptr<speed>> m_speed_components;
    std::vector<std::unique_ptr<tag>> m_tag_components;
    std::vector<std::unique_ptr<sprite>> m_sprite_components;
    std::vector<std::unique_ptr<animated_sprite>> m_animated_sprite_components;
    std::vector<std::unique_ptr<position>> m_position_components;

    std::map<entity, size_t> m_entity_to_component_map;


};

#endif
