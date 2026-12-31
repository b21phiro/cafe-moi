#ifndef CAFEMOI_ANIMATED_SPRITE_H
#define CAFEMOI_ANIMATED_SPRITE_H

#include <map>

#include "animation_enum.h"
#include "sprite.h"
#include "animation.h"

struct animated_sprite : sprite
{

    std::map<animation_enum, animation> m_animations;
    animation_enum m_current_animation;

    explicit animated_sprite(sf::Sprite&& s);

    void add_animation(animation_enum e, std::vector<sf::IntRect>&& frames, bool flip = false);

    void play(animation_enum e);

    void update();


};

#endif
