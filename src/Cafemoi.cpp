#include "Cafemoi.h"
#include "pugixml.hpp"

Cafemoi::Cafemoi(sf::RenderWindow&& window)
    : m_initializedSuccessfully(true)
    , m_window(std::move(window))
{
    initWindow();
    initWorld();
}

void Cafemoi::start()
{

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

void Cafemoi::initWindow()
{

    const std::filesystem::path file = "resources/Data/Settings/WindowSettings.xml";
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(file.c_str());

    if (!result)
    {
        throw std::runtime_error("[ Cafemoi::initWindow ]\nFile: \"" + file.string() + "\""
            + "\nReason: " + result.description()
            + "\n");
    }

    const pugi::xml_node windowSettings = doc.child("WindowSettings");
    m_window.setTitle(windowSettings.child_value("Title"));
    m_window.setSize({
        std::stoul(windowSettings.child("ScreenResolution").child_value("Width")),
        std::stoul(windowSettings.child("ScreenResolution").child_value("Height"))
    });
}

void Cafemoi::initWorld()
{
    m_world = std::make_unique<World>(World::FromFile("resources/Data/Maps/World.xml"));
}
