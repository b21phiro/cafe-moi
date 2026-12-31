#include "systems/render_system.h"
#include "components/sprite.h"
#include <SFML/Graphics/RenderWindow.hpp>

#include "components/animated_sprite.h"

render_system::render_system()
{}

void render_system::process(
    sf::RenderWindow& window,
    std::vector<std::unique_ptr<sprite>>& sprites,
    std::vector<std::unique_ptr<animated_sprite>>& animated_sprites
)
{
    for (const auto& sprite : sprites)
    {
        if (sprite != nullptr)
        {
            window.draw(sprite->s);
        }
    }
    for (const auto& sprite : animated_sprites)
    {
        if (sprite != nullptr)
        {
            sprite->update();
            window.draw(sprite->s);
        }
    }
}