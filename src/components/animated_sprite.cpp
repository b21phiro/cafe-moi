#include "components/animated_sprite.h"
#include <iostream>

animated_sprite::animated_sprite(sf::Sprite &&s)
    : sprite(std::move(s))
    , m_current_animation(e_unknown_anim)
{
    this->s.setOrigin(this->s.getLocalBounds().getCenter());
}

void animated_sprite::add_animation(animation_enum e, std::vector<sf::IntRect>&& frames, bool flip)
{
    auto anim = animation(s, std::move(frames));
    if (flip)
    {
        anim.flip();
    }
    m_animations.insert(std::pair(e, std::move(anim)));
}

void animated_sprite::play(animation_enum e)
{

    // Already playing the animation.
    if (e == m_current_animation) return;

    std::cout << "[ animated_sprite::play() ] play " << e << "\n";
    if (m_animations.find(e) == m_animations.end())
    {
        std::cerr << "[ animated_sprite::play() ] Unknown animation\n";
        m_current_animation = e_unknown_anim;
        return;
    }

    if (m_current_animation != e_unknown_anim)
    {
        m_animations.at(m_current_animation).stop();
    }
    m_current_animation = e;
    m_animations.at(m_current_animation).play();

}

void animated_sprite::update()
{
    if (m_current_animation == e_unknown_anim) return;
    m_animations.at(m_current_animation).update();
}
