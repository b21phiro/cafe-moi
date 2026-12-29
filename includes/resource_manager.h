#ifndef CAFEMOI_RESOURCE_MANAGER_H
#define CAFEMOI_RESOURCE_MANAGER_H

#include <map>
#include <memory>
#include <SFML/Graphics/Font.hpp>

enum texture_ids
{
    t_character_base,
    t_hair_styles,
    t_unknown,
};

class resource_manager
{
public:

    static std::shared_ptr<sf::Font> g_font;
    static std::map<texture_ids, std::shared_ptr<sf::Texture>> g_textures;

    static void load_font(const std::filesystem::path& path);
    static const std::shared_ptr<sf::Font>& get_font();

    static void load_texture(texture_ids id, const std::filesystem::path& path);
    static const std::shared_ptr<sf::Texture>& get_texture(texture_ids id);
    static void release_texture(texture_ids id);

    static const std::string& error_message();
    static bool has_error();

    static void release_all_resources();

private:

    static bool m_has_error;

    static std::string m_error_message;;

};

#endif
