#ifndef CAFEMOI_KEYBOARD_H
#define CAFEMOI_KEYBOARD_H

#include <vector>
#include <SFML/Window/Keyboard.hpp>

class keyboard
{
public:

    keyboard();

    void update();

    bool was_key_pressed(sf::Keyboard::Key key);

    bool was_key_released(sf::Keyboard::Key key);

private:

    std::vector<sf::Keyboard::Key> m_keys_down_now;
    std::vector<sf::Keyboard::Key> m_keys_down_before;

    bool is_key_down(sf::Keyboard::Key key);
    bool was_key_down_before(sf::Keyboard::Key key);

};

#endif
