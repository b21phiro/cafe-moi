#ifndef CAFEMOI_RENDER_SYSTEM_H
#define CAFEMOI_RENDER_SYSTEM_H

#include <vector>

namespace sf { class RenderWindow; }

struct sprite;
struct animated_sprite;

class render_system
{
public:

    render_system();

    void process(
        sf::RenderWindow& window,
        std::vector<std::unique_ptr<sprite>>& sprites,
        std::vector<std::unique_ptr<animated_sprite>>& animated_sprites
    );

};

#endif
