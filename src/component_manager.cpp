#include "component_manager.h"

#include <iostream>

component_manager::component_manager()
{
}

// Speed.
void component_manager::add_speed(const entity e, speed&& c)
{
    if (!is_entity_registered(e))
    {
        std::cerr << "[ component_manager::add_speed() ] entity id \"" << e << "\" has not been registered!\n";
        return;
    }
    m_speed_components[m_entity_to_component_map[e]] = std::make_unique<speed>(c);
}
bool component_manager::has_speed(const entity e)
{
    if (!is_entity_registered(e)) return false;
    const size_t p = m_entity_to_component_map.at(e);
    const auto& s = m_speed_components[p];
    return s != nullptr;
}
bool component_manager::has_speed(const e_tag tag)
{
    int e = -1;
    for (auto& t : m_tag_components)
    {
        e++;
        if (t == nullptr || t->e_value != tag) continue;
        return m_speed_components[e] != nullptr;
    }
    return false;
}

std::vector<std::unique_ptr<speed>>& component_manager::get_speeds()
{
    return m_speed_components;
}
std::unique_ptr<speed>& component_manager::get_speed(entity e)
{
   return m_speed_components.at(m_entity_to_component_map[e]);
}
std::unique_ptr<speed>& component_manager::get_speed(const e_tag tag)
{
    int e = -1;
    for (auto& t : m_tag_components)
    {
        e++;
        if (t == nullptr || t->e_value != tag) continue;
        return m_speed_components[e];
    }
    throw std::out_of_range("Entity does not have a speed component");
}

// Tag.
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


// Sprite.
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

// Animated sprite
void component_manager::add_animated_sprite(const entity e, animated_sprite&& c)
{
    if (!is_entity_registered(e))
    {
        std::cerr << "[ component_manager::add_animated_sprite() ] entity id \"" << e << "\" has not been registered!\n";
        return;
    }
    m_animated_sprite_components[m_entity_to_component_map[e]] = std::make_unique<animated_sprite>(c);
}
bool component_manager::has_animated_sprite(const entity e)
{
    if (!is_entity_registered(e)) return false;
    const size_t p = m_entity_to_component_map.at(e);
    const auto& s = m_animated_sprite_components[p];
    return s != nullptr;
}
bool component_manager::has_animated_sprite(const e_tag tag)
{
    int e = -1;
    for (auto& t : m_tag_components)
    {
        e++;
        if (t == nullptr || t->e_value != tag) continue;
        return m_animated_sprite_components[e] != nullptr;
    }
    return false;
}
std::vector<std::unique_ptr<animated_sprite>>& component_manager::get_animated_sprites()
{
    return m_animated_sprite_components;
}
std::unique_ptr<animated_sprite>& component_manager::get_animated_sprite(entity e)
{
    return m_animated_sprite_components.at(m_entity_to_component_map[e]);
}
std::unique_ptr<animated_sprite>& component_manager::get_animated_sprite(const e_tag tag)
{
    int e = -1;
    for (auto& t : m_tag_components)
    {
        e++;
        if (t == nullptr || t->e_value != tag) continue;
        return m_animated_sprite_components[e];
    }
    throw std::out_of_range("Entity does not have animated sprite component");
}

// Position
void component_manager::add_position(const entity e, position&& c)
{
    if (!is_entity_registered(e))
    {
        std::cerr << "[ component_manager::add_position() ] entity id \"" << e << "\" has not been registered!\n";
        return;
    }
    m_position_components[m_entity_to_component_map[e]] = std::make_unique<position>(c);
}
std::vector<std::unique_ptr<position>>& component_manager::get_positions()
{
    return m_position_components;
}

// Component manager.
void component_manager::register_entity(entity e)
{
    std::cout << "[ component_manager::register_entity() ] registering entity id \"" << e << "\"\n";
    m_speed_components.push_back(nullptr);
    m_sprite_components.push_back(nullptr);
    m_tag_components.push_back(nullptr);
    m_position_components.push_back(nullptr);
    m_animated_sprite_components.push_back(nullptr);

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
    m_position_components[pos] = nullptr;
    m_animated_sprite_components[pos] = nullptr;

    m_entity_to_component_map.erase(e);

}
bool component_manager::is_entity_registered(const entity e)
{
    return m_entity_to_component_map.find(e) != m_entity_to_component_map.end();
}
