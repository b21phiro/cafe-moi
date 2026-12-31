#include "game.h"
#include <iostream>
#include "cafemoi.h"
#include "keyboard.h"
#include "resource_manager.h"

game::game()
    : m_cafemoi(nullptr)
{
}

game::~game()
{

    // restore window/view.
    const auto& window = m_cafemoi->get_window();
    const auto view = window->getDefaultView();
    window->setView(view);
    m_cafemoi = nullptr;

    resource_manager::release_texture(t_character_base);
    resource_manager::release_texture(t_hair_styles);

}

void game::initialize_game(cafemoi& cafemoi)
{
    std::cout << "[ game::initialize_game() ] initializing game\n";

    m_cafemoi = &cafemoi;

    load_game_textures();

    m_camera.initialize();

    initialize_player();
}

void game::update(pointer& p, keyboard& k)
{

    sf::Time dt = m_clock.restart();

    if (k.was_key_released(sf::Keyboard::Key::Escape))
    {
        exit();
    }

    // Systems
    const auto& entities = m_entity_manager.get_active_entities();

    auto& animated_sprites = m_component_manager.get_animated_sprites();
    auto& sprites = m_component_manager.get_sprites();
    auto& positions = m_component_manager.get_positions();
    auto& tags = m_component_manager.get_tags();
    auto& speeds = m_component_manager.get_speeds();

    handle_player_input(k);

    m_movement_system.process(entities, speeds, tags, sprites, animated_sprites, positions, dt);

    // Managers
    m_entity_manager.update();
}

void game::draw(sf::RenderWindow& window)
{
    auto& sprites = m_component_manager.get_sprites();
    auto& animated_sprites = m_component_manager.get_animated_sprites();

    window.setView(m_camera.get_view());
    m_render_system.process(window, sprites, animated_sprites);
}

void game::play()
{
    if (m_cafemoi)
        m_cafemoi->play();
}

void game::exit()
{
    if (m_cafemoi)
        m_cafemoi->exit();
}

void game::load_game_textures()
{
    std::cout << "[ game::load_game_textures() ] loading game textures\n";

    resource_manager::load_texture(t_character_base, "resources/textures/character_base.png");
    resource_manager::load_texture(t_hair_styles, "resources/textures/hair_styles.png");
}

entity game::create_entity()
{
    const entity e = m_entity_manager.create_new_entity();
    m_component_manager.register_entity(e);
    m_entity_manager.add_entity(e);
    return e;
}

void game::remove_entity(const entity e)
{
    m_entity_manager.kill_entity(e);
    m_component_manager.remove_entity(e);
}

void game::initialize_player()
{
    const auto player = create_entity();
    m_component_manager.add_speed(player, speed());
    m_component_manager.add_position(player, position());
    m_component_manager.add_tag(player, tag(e_player));

    m_component_manager.add_animated_sprite(player, animated_sprite(
        sf::Sprite(
            *resource_manager::get_texture(t_character_base),
            sf::IntRect({ 0, 0 }, { 16, 16 }) )));

    auto& player_sprite = m_component_manager.get_animated_sprite(player);

    player_sprite->add_animation(e_base_character_idle_up, {
       {{48,0},{16,16}},
    });

    player_sprite->add_animation(e_base_character_walk_up, {
       {{48,0},{16,16}},
       {{64,0},{16,16}},
       {{48,0},{16,16}},
       {{80,0},{16,16}}
   });

    player_sprite->add_animation(e_base_character_walk_right, {
        {{96,0},{16,16}},
        {{112,0},{16,16}},
        {{96,0},{16,16}},
        {{128,0},{16,16}}
    });

    player_sprite->add_animation(e_base_character_idle_right, {
       {{96,0},{16,16}},
    });

    player_sprite->add_animation(e_base_character_walk_down, {
        {{0,0},{16,16}},
        {{16,0},{16,16}},
        {{0,0},{16,16}},
        {{32,0},{16,16}}
    });

    player_sprite->add_animation(e_base_character_idle_down, {
        {{0,0},{16,16}},
    });

    player_sprite->add_animation(e_base_character_walk_left, {
        {{96,0},{16,16}},
        {{112,0},{16,16}},
        {{96,0},{16,16}},
        {{128,0},{16,16}}
    }, true);

    player_sprite->add_animation(e_base_character_idle_left, {
        {{96,0},{16,16}},
    }, true);

    m_entity_manager.add_entity(player);

}

void game::handle_player_input(keyboard& k)
{
    if (!m_component_manager.has_speed(e_player) || !m_component_manager.has_animated_sprite(e_player)) return;

    const auto& player_speed = m_component_manager.get_speed(e_player);
    const auto& player_sprite = m_component_manager.get_animated_sprite(e_player);
    player_speed->stop();

    if (k.is_key_down(sf::Keyboard::Key::D) || k.is_key_down(sf::Keyboard::Key::Right))
    {
        player_speed->set_x(1);
    }
    if (k.is_key_down(sf::Keyboard::Key::A) || k.is_key_down(sf::Keyboard::Key::Left))
    {
        player_speed->set_x(-1);
    }
    if (k.is_key_down(sf::Keyboard::Key::W) || k.is_key_down(sf::Keyboard::Key::Up))
    {
        player_speed->set_y(-1);
    }
    if (k.is_key_down(sf::Keyboard::Key::S) || k.is_key_down(sf::Keyboard::Key::Down))
    {
        player_speed->set_y(1);
    }

    if (player_speed->current_value.x == 0 && player_speed->current_value.y == 0)
    {
        const auto& previous_speed = player_speed->previous_value;
        if (previous_speed.x > 0)
        {
            player_sprite->play(e_base_character_idle_right);
        }
        if (previous_speed.x < 0)
        {
            player_sprite->play(e_base_character_idle_left);
        }
        if (previous_speed.y > 0)
        {
            player_sprite->play(e_base_character_idle_down);
        }
        if (previous_speed.y < 0)
        {
            player_sprite->play(e_base_character_idle_up);
        }
    } else
    {
        const auto& current_speed = player_speed->current_value;
        if (current_speed.x > 0)
        {
            player_sprite->play(e_base_character_walk_right);
        }
        else if (current_speed.x < 0)
        {
            player_sprite->play(e_base_character_walk_left);
        }
        else if (current_speed.y > 0)
        {
            player_sprite->play(e_base_character_walk_down);
        }
        else if (current_speed.y < 0)
        {
            player_sprite->play(e_base_character_walk_up);
        }
    }

}