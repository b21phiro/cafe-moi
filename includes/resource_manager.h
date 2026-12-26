#ifndef CAFEMOI_RESOURCE_MANAGER_H
#define CAFEMOI_RESOURCE_MANAGER_H

#include <memory>
#include <SFML/Graphics/Font.hpp>

class resource_manager
{
public:

    static std::shared_ptr<sf::Font> g_font;

    static void load_font(const std::filesystem::path& path);
    static const std::shared_ptr<sf::Font>& get_font();

    static const std::string& error_message();
    static bool has_error();

    static void release_all_resources();

private:

    static bool m_has_error;

    static std::string m_error_message;;

};

#endif
