#include "resource_manager.h"

std::shared_ptr<sf::Font> resource_manager::g_font = nullptr;
std::string resource_manager::m_error_message;
bool resource_manager::m_has_error = false;

void resource_manager::load_font(const std::filesystem::path& path)
{
    g_font = std::make_shared<sf::Font>(path);
    if (!g_font->openFromFile(path))
    {
        m_has_error = true;
        m_error_message = "Failed to load font";
        g_font.reset();
    }
}

const std::shared_ptr<sf::Font>& resource_manager::get_font()
{
    return g_font;
}

bool resource_manager::has_error()
{
    return m_has_error;
}

const std::string& resource_manager::error_message()
{
    return m_error_message;
}

void resource_manager::release_all_resources()
{
    g_font.reset();
    m_error_message = "";
    m_has_error = false;
}
