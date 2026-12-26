#include "keyboard.h"

#include <iostream>
#include <ostream>

keyboard::keyboard()
    : m_keys_down_now({})
    , m_keys_down_before(m_keys_down_now)
{
}

void keyboard::update()
{
    m_keys_down_before = m_keys_down_now;
    m_keys_down_now.clear();

    for (int k = 0; k < sf::Keyboard::KeyCount; k++)
    {
        if (const auto c = static_cast<sf::Keyboard::Key>(k); sf::Keyboard::isKeyPressed(c))
        {
            m_keys_down_now.push_back(c);
        }
    }

}

bool keyboard::was_key_pressed(const sf::Keyboard::Key key)
{
    return is_key_down(key) && !was_key_down_before(key);
}

bool keyboard::was_key_released(const sf::Keyboard::Key key)
{
    return !is_key_down(key) && was_key_down_before(key);
}

bool keyboard::is_key_down(const sf::Keyboard::Key key)
{
    return std::find(m_keys_down_now.begin(), m_keys_down_now.end(), key) != m_keys_down_now.end();
}

bool keyboard::was_key_down_before(const sf::Keyboard::Key key)
{
    return std::find(m_keys_down_before.begin(), m_keys_down_before.end(), key) != m_keys_down_before.end();
}
