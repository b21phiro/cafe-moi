#include "component_manager.h"

#include <iostream>

component_manager::component_manager()
{
}

void component_manager::add_speed(const entity e, speed&& c)
{
    if (!is_entity_registered(e))
    {
        std::cerr << "[ component_manager::add_speed() ] entity id \"" << e << "\" has not been registered!\n";
        return;
    }
    m_speed_components[m_entity_to_component_map[e]] = std::make_unique<speed>(c);
}

std::vector<std::unique_ptr<speed>>& component_manager::get_speed()
{
    return m_speed_components;
}

void component_manager::add_tag(const entity e, tag&& c)
{
    if (!is_entity_registered(e))
    {
        std::cerr << "[ component_manager::add_tag() ] entity id \"" << e << "\" has not been registered!\n";
        return;
    }
    m_tag_components[m_entity_to_component_map[e]] = std::make_unique<tag>(c);
}

std::vector<std::unique_ptr<tag>>& component_manager::get_tags()
{
    return m_tag_components;
}

void component_manager::add_sprite(const entity e, sprite&& c)
{
    if (!is_entity_registered(e))
    {
        std::cerr << "[ component_manager::add_sprite() ] entity id \"" << e << "\" has not been registered!\n";
        return;
    }
    m_sprite_components[m_entity_to_component_map[e]] = std::make_unique<sprite>(c);
}

std::vector<std::unique_ptr<sprite>>& component_manager::get_sprites()
{
    return m_sprite_components;
}

void component_manager::register_entity(entity e)
{
    std::cout << "[ component_manager::register_entity() ] registering entity id \"" << e << "\"\n";
    m_speed_components.push_back(nullptr);
    m_sprite_components.push_back(nullptr);
    m_tag_components.push_back(nullptr);
    size_t pos = m_tag_components.size() - 1;
    m_entity_to_component_map.insert(std::make_pair(e, pos));
}

void component_manager::remove_entity(entity e)
{
    std::cout << "[ component_manager::remove_entity() ] removing entity id \"" << e << "\"\n";
    if (!is_entity_registered(e))
    {
        std::cerr << "[ component_manager::remove_entity() ] entity id \"" << e << "\" has not been registered!\n";
        return;
    }

    const size_t pos = m_entity_to_component_map[e];
    m_speed_components[pos] = nullptr;
    m_tag_components[pos] = nullptr;
    m_sprite_components[pos] = nullptr;
    m_entity_to_component_map.erase(e);

}

bool component_manager::is_entity_registered(const entity e)
{
    return m_entity_to_component_map.find(e) != m_entity_to_component_map.end();
}
