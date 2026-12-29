#include "systems/render_system.h"
#include "components/sprite.h"
#include <SFML/Graphics/RenderWindow.hpp>

render_system::render_system()
{}

void render_system::process(sf::RenderWindow &window, std::vector<std::unique_ptr<sprite>>& sprites)
{
    for (const auto& sprite : sprites)
    {
        if (sprite == nullptr) continue;
        window.draw(sprite->s);
    }
}