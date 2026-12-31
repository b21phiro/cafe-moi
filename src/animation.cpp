#include "animation.h"
#include <utility>
#include <SFML/Graphics/Sprite.hpp>

animation::animation(sf::Sprite& sprite, std::vector<sf::IntRect>&& frames)
    : m_sprite_ptr(&sprite)
    , m_frames(std::move(frames))
    , m_current_frame(0)
    , m_duration(sf::milliseconds(150))
    , m_is_flipped(false)
{
}

void animation::play()
{
    m_clock.reset();
    m_clock.start();
    next_frame();
}

void animation::stop()
{
    m_current_frame = 0;
    m_clock.stop();
    m_clock.reset();
}

void animation::update()
{
    if (m_clock.getElapsedTime().asMilliseconds() > m_duration.asMilliseconds())
    {
        m_clock.restart();
        next_frame();
    }
    if (m_is_flipped)
    {
        m_sprite_ptr->setScale({ -1.f, 1.f });
    } else
    {
        m_sprite_ptr->setScale({ 1.f, 1.f });
    }
}


void animation::next_frame()
{

    const auto& frame = m_frames[m_current_frame];
    m_sprite_ptr->setTextureRect(frame);

    if (m_current_frame < m_frames.size() - 1)
    {
        m_current_frame++;
    } else
    {
        m_current_frame = 0;
    }

}

void animation::flip()
{
    m_is_flipped = true;
}
