#include "component_manager.h"

component_manager::component_manager()
{
}

void component_manager::add_speed(entity e, speed&& speed)
{
    m_speed_components.insert(std::pair(e, speed));
}

void component_manager::add_tag(entity e, tag&& tag)
{
    m_tag_components.insert(std::pair(e, tag));
}
