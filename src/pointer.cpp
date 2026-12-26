#include "pointer.h"

#include <SFML/Window/Mouse.hpp>
#include <SFML/Window/Window.hpp>

pointer::pointer()
    : m_is_action_down_now(false)
    , m_was_action_down_before(m_is_action_down_now)
{}

void pointer::update(const sf::Window& window)
{

    // Action button.
    m_was_action_down_before = m_is_action_down_now;
    m_is_action_down_now = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);

    // Pointer position in relative of the window.
    m_position = sf::Mouse::getPosition(window);

}

bool pointer::was_action_pressed() const
{
    return m_is_action_down_now && !m_was_action_down_before;
}

bool pointer::was_action_released() const
{
    return !m_is_action_down_now && m_was_action_down_before;
}

sf::Vector2i pointer::get_position() const
{
    return m_position;
}
