#include "cafemoi.h"

#include <iostream>

cafemoi::cafemoi()
    : m_isRunning(false)
    , m_windowPtr(nullptr)
{

    // Initialize window
    m_windowPtr = std::make_unique<sf::RenderWindow>(
        sf::VideoMode({ 1280, 720 }), "Cafe moi");

}

void cafemoi::start()
{
    std::cout << "[ cafemoi::start() ] starting game\n";

    // Renderer
    m_isRunning = true;
    while (m_isRunning)
    {
        while (const std::optional event = m_windowPtr->pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                m_isRunning = false;
            }
        }
        update();
        draw();
    }

}

void cafemoi::update()
{

}

void cafemoi::draw()
{
    m_windowPtr->clear(sf::Color::Black);
    m_windowPtr->display();
}