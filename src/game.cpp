#include "game.h"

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

void game::update(const pointer& p)
{

}

void game::draw(sf::RenderWindow& window)
{

}
