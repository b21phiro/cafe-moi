#include "Cafemoi.h"
#include <filesystem>
#include "pugixml.hpp"
#include "State/InitialState.h"

Cafemoi::Cafemoi(sf::RenderWindow&& window)
    : m_window(std::move(window))
{
    init();
    initWindow();
    //initWorld();
}

void Cafemoi::start()
{

    while (m_window.isOpen())
    {
        input();
        update();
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

void Cafemoi::init()
{
    std::unique_ptr<State> state = std::make_unique<InitialState>(*this);
    setState(std::move(state));
}

void Cafemoi::setState(std::unique_ptr<State> newState)
{
    m_state = std::move(newState);
}

void Cafemoi::resume()
{
    m_state->resume();
}

void Cafemoi::exit()
{
    m_state->exit();
}

void Cafemoi::exitToDesktop()
{
    m_window.close();
}

void Cafemoi::input()
{
    while (const std::optional event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            m_window.close();
        }
    }
    m_state->input();
}

void Cafemoi::update()
{
    m_state->update();
}
