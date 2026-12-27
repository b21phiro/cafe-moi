#include "game.h"

#include <iostream>

#include "cafemoi.h"
#include "keyboard.h"

game::game()
    : m_cafemoi(nullptr)
{
}

game::~game()
{
    m_cafemoi = nullptr;
}

void game::initialize_game(cafemoi& cafemoi)
{
    std::cout << "[ game::initialize_game() ] initializing game\n";

    m_cafemoi = &cafemoi;

    // Initialize entities

    // Player
    auto player_id = m_entity_manager.create_new_entity();
    m_entity_manager.add_entity(player_id);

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
