#include "systems/movement_system.h"
#include <iostream>
#include "components/speed.h"
#include "components/sprite.h"
#include "components/animated_sprite.h"
#include <SFML/System/Time.hpp>

movement_system::movement_system()
{
}

void movement_system::process(
    const std::vector<entity>& entities,
    const std::vector<std::unique_ptr<speed>>& speeds,
    std::vector<std::unique_ptr<tag>>& tags,
    const std::vector<std::unique_ptr<sprite>>& sprites,
    const std::vector<std::unique_ptr<animated_sprite>>& animated_sprites,
    const std::vector<std::unique_ptr<position>>& positions,
    const sf::Time& dt)
{
    for (const auto& entity : entities)
    {
        auto& speed = speeds[entity];
        auto& position = positions[entity];

        if (position == nullptr || speed == nullptr) continue;

        position->move_world_position(sf::Vector2f(
            static_cast<float>(speed->current_value.x) * dt.asSeconds() * 100.f,
            static_cast<float>(speed->current_value.y) * dt.asSeconds() * 100.f
        ));

        auto& sprite = sprites[entity];
        if (sprite != nullptr)
        {
            sprite->s.setPosition(position->world_position);
        }

        auto& animated_sprite = animated_sprites[entity];
        if (animated_sprite != nullptr)
        {
            animated_sprite->s.setPosition(position->world_position);
        }

    }
}
