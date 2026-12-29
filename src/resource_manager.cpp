#include "resource_manager.h"
#include <iostream>

std::shared_ptr<sf::Font> resource_manager::g_font = nullptr;
std::map<texture_ids, std::shared_ptr<sf::Texture>> resource_manager::g_textures = {};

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

void resource_manager::load_texture(texture_ids id, const std::filesystem::path& path)
{
    sf::Texture texture;
    if (!texture.loadFromFile(path))
    {
        m_has_error = true;
        m_error_message = "Failed to load texture " + path.string() + "\n";
        return;
    }
    g_textures.insert(std::pair(id, std::make_shared<sf::Texture>(std::move(texture))));
}

void resource_manager::release_texture(texture_ids id)
{
    if (g_textures.find(id) == g_textures.end())
    {
        std::cerr << "[ resource_manager::release_texture() ] no such texture to release. Id: \"" << id << "\"\n";
        return;
    }
    g_textures.erase(g_textures.find(id));
}

const std::shared_ptr<sf::Texture>& resource_manager::get_texture(const texture_ids id)
{
    if (g_textures.find(id) == g_textures.end())
    {
        throw std::runtime_error("Texture id " + std::to_string(id) + " not found");
    }
    return g_textures.at(id);
}

void resource_manager::release_all_resources()
{
    g_font.reset();
    m_error_message = "";
    m_has_error = false;
}
