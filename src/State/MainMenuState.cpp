#include "MainMenuState.h"
#include <iostream>

#include "GameState.h"
#include "InitialState.h"
#include "../Cafemoi.h"
#include "SFML/Window/Keyboard.hpp"

MainMenuState::MainMenuState(Cafemoi& game)
    : m_game(game)
{
    std::cout << "Init Main menu\n";
}

void MainMenuState::resume()
{
    auto gameState = std::make_unique<GameState>(m_game);
    m_game.setState(std::move(gameState));
}

void MainMenuState::exit()
{
    auto initialState = std::make_unique<InitialState>(m_game);
    m_game.setState(std::move(initialState));
}

void MainMenuState::input()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
    {
        resume();
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
    {
        exit();
    }
}

void MainMenuState::update()
{
    std::cout << "Menu\n";
}
