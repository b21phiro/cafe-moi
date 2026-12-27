#ifndef CAFEMOI_COMPONENT_MANAGER_H
#define CAFEMOI_COMPONENT_MANAGER_H

#include <map>
#include "entity_manager.h"
#include "components/speed.h"
#include "components/tag.h"

class component_manager
{
public:

    component_manager();

    void add_speed(entity e, speed&& speed);
    void add_tag(entity e, tag&& tag);

private:

    std::map<entity, speed> m_speed_components;
    std::map<entity, tag> m_tag_components;

};

#endif
