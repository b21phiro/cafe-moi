#include "Cafemoi.h"

Cafemoi::Cafemoi()
    : m_currentState(Initial)
    , m_window(sf::VideoMode({ 512u, 288u }), "Cafe Moi")
{}

void Cafemoi::start()
{
    while (m_window.isOpen())
    {
        while (const std::optional event = m_window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                m_window.close();
            }
        }
    }
}