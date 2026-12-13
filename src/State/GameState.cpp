#include "GameState.h"
#include <iostream>
#include "MainMenuState.h"
#include "../Cafemoi.h"

GameState::GameState(Cafemoi& game)
    : m_game(game)
{
    std::cout << "Init Game\n";
}

void GameState::resume()
{
}

void GameState::exit()
{
    auto mainMenuState = std::make_unique<MainMenuState>(m_game);
    m_game.setState(std::move(mainMenuState));
}

void GameState::input()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
    {
        exit();
    }
}

void GameState::update()
{
    std::cout << "Game\n";
}
