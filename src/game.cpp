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

    // Player
    const auto player = create_entity();
    m_component_manager.add_speed(player, speed());
    m_component_manager.add_tag(player, tag(e_player));
    m_component_manager.add_sprite(player, sprite(
        sf::Sprite(
            *resource_manager::get_texture(t_character_base),
            sf::IntRect({ 0, 0 }, { 16, 16 }) )));
    m_entity_manager.add_entity(player);
}

void game::update(const pointer& p, keyboard& k)
{
    if (k.was_key_released(sf::Keyboard::Key::Escape))
    {
        exit();
    }
    m_entity_manager.update();
}

void game::draw(sf::RenderWindow& window)
{
    window.setView(m_camera.get_view());
    m_render_system.process(window, m_component_manager.get_sprites());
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