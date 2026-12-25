#include "cafemoi.h"

#include <iostream>

#include "data_file.h"

cafemoi::cafemoi()
    : m_isRunning(false)
    , m_windowPtr(nullptr)
{

    // Load window settings
    data_file window_settings;
    window_settings.load_from_file("resources/data/window-settings.txt");
    if (!window_settings.load_success())
    {
        std::cout << window_settings.error_message() << "\n";
        throw;
    }

    // Initialize window
    auto window_title = window_settings.get_string("window_title");
    auto window_width = window_settings.get_int("window_width");
    auto window_height = window_settings.get_int("window_height");
    m_windowPtr = std::make_unique<sf::RenderWindow>(
        sf::VideoMode({
            static_cast<unsigned int>(window_width),
            static_cast<unsigned int>(window_height)}),
            window_title);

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

void cafemoi::exit()
{
    std::cout << "[ cafemoi::exit() ] exiting application\n";
}

void cafemoi::update()
{

}

void cafemoi::draw()
{
    m_windowPtr->clear(sf::Color::Black);
    m_windowPtr->display();
}