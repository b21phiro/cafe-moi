#include "game.h"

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
    m_cafemoi = &cafemoi;
}

void game::update(const pointer& p, keyboard& k)
{
    if (k.was_key_released(sf::Keyboard::Key::Escape))
    {
        exit();
    }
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
