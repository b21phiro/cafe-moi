#include "InitialState.h"
#include <filesystem>
#include <iostream>
#include "MainMenuState.h"
#include "../Cafemoi.h"

InitialState::InitialState(Cafemoi& game)
    : m_game(game)
{

}

void InitialState::resume()
{
    std::cout << "Resume to main menu\n";
    auto mainMenu = std::make_unique<MainMenuState>(m_game);
    m_game.setState(std::move(mainMenu));
}

void InitialState::exit()
{
    m_game.exitToDesktop();
}

void InitialState::input()
{
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
    {
        resume();
    } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
    {
        exit();
    }
}

void InitialState::update()
{
    std::cout << "Initial\n";
}
