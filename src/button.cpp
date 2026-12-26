#include "button.h"
#include "resource_manager.h"
#include <SFML/Graphics/RenderWindow.hpp>

button::button()
    : m_hotkey(sf::Keyboard::Key::Unknown)
    , e_state(idle)
    , m_needs_update(false)
    , m_is_state_updated(false)
    , m_width(200.f)
    , m_height(60.f)
    , m_stroke_width(1.f)
    , m_stroke_colour(sf::Color::White)
    , m_selected_stroke_colour(sf::Color::Yellow)
    , m_hovered_stroke_colour(sf::Color::White)
    , m_disabled_stroke_colour(sf::Color::White)
    , m_colour(sf::Color::White)
    , m_hovered_colour(sf::Color::Black)
    , m_selected_colour(sf::Color::Black)
    , m_disabled_colour(sf::Color::Black)
    , m_text_ptr(nullptr)
    , m_text_colour(sf::Color::Black)
    , m_hovered_text_colour(sf::Color::White)
    , m_selected_text_colour(sf::Color::Yellow)
    , m_disabled_text_colour(sf::Color::White)
    , m_text_size(32)
    , m_position({ 0.f , 0.f }
    )
{
    m_rect = sf::RectangleShape({ m_width, m_height });
    m_rect.setPosition(m_position);
    m_rect.setSize({ m_width, m_height });
    m_rect.setFillColor(m_colour);
    m_rect.setOrigin(m_origin);
}

void button::update()
{

    if (m_needs_update)
    {
        m_rect.setPosition(m_position);
        m_rect.setSize({ m_width, m_height });
        m_rect.setOrigin(m_origin);
        m_rect.setOutlineThickness(m_stroke_width);

        if (m_text_ptr == nullptr)
        {
            m_text_ptr = std::make_unique<sf::Text>(*resource_manager::get_font());
            m_text_ptr->setString(m_text_value);
            m_text_ptr->setCharacterSize(m_text_size);
            center_text();
        }

        if (m_text_ptr != nullptr)
        {
            m_text_ptr->setString(m_text_value);
            m_text_ptr->setCharacterSize(m_text_size);
            center_text();
        }

        if (!m_is_state_updated)
        {
            m_is_state_updated = true;
            switch (e_state)
            {
                case selected:
                    m_rect.setFillColor(m_selected_colour);
                    m_rect.setOutlineColor(m_selected_stroke_colour);
                    if (m_text_ptr != nullptr)
                        m_text_ptr->setFillColor(m_selected_text_colour);
                    break;
                case disabled:
                    m_rect.setFillColor(m_disabled_colour);
                    m_rect.setOutlineColor(m_disabled_stroke_colour);
                    if (m_text_ptr != nullptr)
                        m_text_ptr->setFillColor(m_disabled_text_colour);
                    break;
                case hovered:
                    m_rect.setFillColor(m_hovered_colour);
                    m_rect.setOutlineColor(m_hovered_stroke_colour);
                    if (m_text_ptr != nullptr)
                        m_text_ptr->setFillColor(m_hovered_text_colour);
                    break;
                case idle:
                default:
                    m_rect.setFillColor(m_colour);
                    m_rect.setOutlineColor(m_colour);
                    if (m_text_ptr != nullptr)
                        m_text_ptr->setFillColor(m_text_colour);
                    break;
            }
        }

        m_needs_update = false;
    }

}

void button::draw(sf::RenderWindow& window) const
{
    window.draw(m_rect);
    if (m_text_ptr != nullptr)
    {
        window.draw(*m_text_ptr);
    }
}

void button::set_size(const sf::Vector2f& size)
{
    m_width = size.x;
    m_height = size.y;
    m_needs_update = true;
}

void button::set_width(float width)
{
    m_width = width;
    m_needs_update = true;
}

void button::set_height(float height)
{
    m_height = height;
    m_needs_update = true;
}

float button::get_width() const
{
    return m_width;
}

float button::get_height() const
{
    return m_height;
}

float button::get_position_x() const
{
    return m_position.x;
}

float button::get_position_y() const
{
    return m_position.y;
}

sf::Vector2f button::get_position() const
{
    return m_position;
}

void button::set_position(const sf::Vector2f& position)
{
    m_position = position;
    m_needs_update = true;
}

void button::set_text(const std::string& text)
{
    m_text_value = text;
    m_needs_update = true;
}

void button::set_text_colour(const sf::Color& text_colour)
{
    m_text_colour = text_colour;
    m_needs_update = true;
}

void button::set_colour(const sf::Color& colour)
{
    m_colour = colour;
    m_needs_update = true;
}

void button::center_text()
{

    const auto my = m_text_ptr->getLocalBounds();
    m_text_ptr->setOrigin({
        my.position.x + my.size.x / 2.f,
        my.position.y + my.size.y / 2.f
    });

    const auto rect = m_rect.getGlobalBounds();
    m_text_ptr->setPosition({
        rect.position.x + rect.size.x / 2.f,
        rect.position.y + rect.size.y / 2.f
    });

}

void button::set_text_size(const int text_size)
{
    m_text_size = text_size;
    m_needs_update = true;
}

void button::set_origin(sf::Vector2f origin)
{
    m_origin = origin;
    m_needs_update = true;
}

void button::set_stroke_width(const float width)
{
    m_stroke_width = width;
    m_needs_update = true;
}

void button::set_stroke_colour(const sf::Color colour)
{
    m_stroke_colour = colour;
    m_needs_update = true;
}

void button::enable()
{
    e_state = idle;
    m_needs_update = true;
    m_is_state_updated = false;
}

void button::disable()
{
    e_state = disabled;
    m_needs_update = true;
    m_is_state_updated = false;
}

bool button::is_disabled() const
{
    return e_state == disabled;
}

void button::hover()
{
    if (e_state == selected || e_state == disabled) return;
    e_state = hovered;
    m_needs_update = true;
    m_is_state_updated = false;
}

void button::blur()
{
    if (e_state == selected || e_state == disabled) return;
    e_state = idle;
    m_needs_update = true;
    m_is_state_updated = false;
}

void button::select()
{
    if (e_state == disabled) return;
    e_state = selected;
    m_needs_update = true;
    m_is_state_updated = false;
}

void button::unselect()
{
    if (e_state == disabled) return;
    e_state = idle;
    m_needs_update = true;
    m_is_state_updated = false;
}

bool button::contains(const sf::Vector2i& position) const
{
    return m_rect.getGlobalBounds().contains(static_cast<sf::Vector2f>(position));
}

void button::reset()
{
    e_state = idle;
    m_needs_update = true;
    m_is_state_updated = false;
}

void button::set_hotkey(const sf::Keyboard::Key &key)
{
    m_hotkey = key;
}

sf::Keyboard::Key button::get_hotkey() const
{
    return m_hotkey;
}

void button::remove_hotkey()
{
    m_hotkey = sf::Keyboard::Key::Unknown;
}
