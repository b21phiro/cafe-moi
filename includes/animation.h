#ifndef CAFEMOI_ANIMATION_H
#define CAFEMOI_ANIMATION_H

#include <vector>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Clock.hpp>

namespace sf { class Sprite; }

class animation
{

public:

    explicit animation(sf::Sprite& sprite, std::vector<sf::IntRect>&& frames);

    void play();

    void stop();

    void update();

    void flip();

private:

    bool m_is_flipped;

    int m_current_frame;
    void next_frame();

    sf::Clock m_clock;
    sf::Time m_duration;

    sf::Sprite* m_sprite_ptr;

    std::vector<sf::IntRect> m_frames;

};

#endif
