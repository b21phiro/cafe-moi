#include "Cafemoi.h"
#include <iostream>

#include "pugixml.hpp"

Cafemoi::Cafemoi(sf::RenderWindow&& window)
    : m_window(std::move(window))
{
    std::cout << "[ Cafe moi ]: Initializing game instance.\n";

    // Window
    std::cout << "[ Cafe moi ]: Initializing window.\n";

    pugi::xml_document windowSettingsDoc;
    pugi::xml_parse_result windowSettingsDocResut = windowSettingsDoc.load_file("resources/Data/Settings/WindowSettings.xml");

    if (!windowSettingsDocResut)
    {
        throw std::runtime_error("Failed to load WindowSettings.xml, does it exist?");
    }

    const pugi::xml_node windowSettings = windowSettingsDoc.child("WindowSettings");
    m_window.setTitle(windowSettings.child_value("Title"));
    m_window.setSize({
        std::stoul(windowSettings.child("ScreenResolution").child_value("Width")),
        std::stoul(windowSettings.child("ScreenResolution").child_value("Height"))
    });

}

void Cafemoi::start()
{
    std::cout << "[ Cafe moi ]: Starting game.\n";

    while (m_window.isOpen())
    {
        // handle events
        while (const std::optional event = m_window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                m_window.close();
            }
        }

        m_window.clear();

        m_window.display();

    }

}
