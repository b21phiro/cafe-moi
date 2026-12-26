#ifndef CAFEMOI_BUTTON_H
#define CAFEMOI_BUTTON_H

#include <SFML/System/Vector2.hpp>
#include <string>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Text.hpp>

#include "SFML/Window/Keyboard.hpp"

class pointer;

namespace sf { class RenderWindow; }

enum button_states
{
    idle,
    selected,
    hovered,
    disabled
};

class button
{
public:

    button();

    void update();
    void draw(sf::RenderWindow& window) const;

    void set_origin(sf::Vector2f origin);

    void set_size(const sf::Vector2f& size);
    void set_width(float width);
    void set_height(float height);
    float get_width() const;
    float get_height() const;

    void set_position(const sf::Vector2f& position);
    float get_position_x() const;
    float get_position_y() const;
    sf::Vector2f get_position() const;

    void set_text(const std::string& text);
    void set_text_colour(const sf::Color& text_colour);
    void set_text_size(int text_size);

    void set_colour(const sf::Color& colour);

    void set_stroke_width(float width);
    void set_stroke_colour(sf::Color colour);

    // Click / unclick
    void select();
    void unselect();

    // Hover / blur
    void hover();
    void blur();

    // Enable / disable
    void disable();
    [[nodiscard]] bool is_disabled() const;

    void enable();

    bool contains(const sf::Vector2i& position) const;

    void reset();

    void set_hotkey(const sf::Keyboard::Key& key);
    [[nodiscard]] sf::Keyboard::Key get_hotkey() const;
    void remove_hotkey();


private:

    sf::Keyboard::Key m_hotkey;

    button_states e_state;

    bool m_needs_update;
    bool m_is_state_updated;

    float m_width;
    float m_height;

    float m_stroke_width;
    sf::Color m_stroke_colour;
    sf::Color m_selected_stroke_colour;
    sf::Color m_hovered_stroke_colour;
    sf::Color m_disabled_stroke_colour;

    sf::Color m_colour;
    sf::Color m_hovered_colour;
    sf::Color m_selected_colour;
    sf::Color m_disabled_colour;

    std::string m_text_value;
    std::unique_ptr<sf::Text> m_text_ptr;
    sf::Color m_text_colour;
    sf::Color m_hovered_text_colour;
    sf::Color m_selected_text_colour;
    sf::Color m_disabled_text_colour;

    int m_text_size;
    void center_text();

    sf::Vector2f m_position;
    sf::RectangleShape m_rect;
    sf::Vector2f m_origin;

};

#endif
