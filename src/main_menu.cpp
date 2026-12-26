#include "main_menu.h"

#include <iostream>

#include "cafemoi.h"

main_menu::main_menu()
    : m_cafemoi(nullptr)
    , m_play_button_ptr(nullptr)
    , m_exit_button_ptr(nullptr)
{
}

main_menu::~main_menu()
{
    m_cafemoi = nullptr;
}

void main_menu::initialize_main_menu(cafemoi& cafemoi)
{

    m_cafemoi = &cafemoi;

    // Play button
    m_play_button_ptr = std::make_unique<button>();
    m_play_button_ptr->set_text("Play");
    m_play_button_ptr->set_text_size(32);
    m_play_button_ptr->set_width(468.f);
    m_play_button_ptr->set_height(64.f);
    m_play_button_ptr->set_colour(sf::Color::White);
    m_play_button_ptr->set_text_colour(sf::Color::Black);
    m_play_button_ptr->set_hotkey(sf::Keyboard::Key::P);
    m_play_button_ptr->set_position({
     (static_cast<float>(cafemoi::g_window_width) - m_play_button_ptr->get_width()) / 2.f,
     (static_cast<float>(cafemoi::g_window_height) - m_play_button_ptr->get_height()) / 2.f });

    // Exit button
    m_exit_button_ptr = std::make_unique<button>();
    m_exit_button_ptr->set_text("Exit");
    m_play_button_ptr->set_text_size(32);
    m_exit_button_ptr->set_width(268.f);
    m_exit_button_ptr->set_height(64.f);
    m_exit_button_ptr->set_colour(sf::Color::White);
    m_exit_button_ptr->set_text_colour(sf::Color::Black);
    m_exit_button_ptr->set_hotkey(sf::Keyboard::Key::E);
    m_exit_button_ptr->set_position({
     (static_cast<float>(cafemoi::g_window_width) - m_exit_button_ptr->get_width()) / 2.f,
     ((static_cast<float>(cafemoi::g_window_height) + m_exit_button_ptr->get_height()) / 2.f) + 16.f });


}

void main_menu::update(const pointer& p, keyboard& k)
{

    // Pointer clicks
    if (p.was_action_pressed())
    {
        if (m_play_button_ptr->contains(p.get_position()))
        {
            if (m_play_button_ptr->is_disabled()) return;
            m_play_button_ptr->select();
        }
        if (m_exit_button_ptr->contains(p.get_position()))
        {
            if (m_exit_button_ptr->is_disabled()) return;
            m_exit_button_ptr->select();
        }
    }
    else if (p.was_action_released())
    {
        if (m_play_button_ptr->contains(p.get_position()))
        {
            if (m_play_button_ptr->is_disabled()) return;
            m_play_button_ptr->unselect();
            play();
        }
        if (m_exit_button_ptr->contains(p.get_position()))
        {
            if (m_exit_button_ptr->is_disabled()) return;
            m_exit_button_ptr->unselect();
            exit();
        }
    }
    else
    {
        if (m_play_button_ptr->contains(p.get_position()))
        {
            m_play_button_ptr->hover();
        } else
        {
            m_play_button_ptr->blur();
        }
        if (m_exit_button_ptr->contains(p.get_position()))
        {
            m_exit_button_ptr->hover();
        } else
        {
            m_exit_button_ptr->blur();
        }
    }

    // Keyboard

    if (k.was_key_pressed(m_play_button_ptr->get_hotkey()))
    {
        m_play_button_ptr->select();
    }
    if (k.was_key_released(m_play_button_ptr->get_hotkey()))
    {
        m_play_button_ptr->unselect();
        play();
    }

    if (k.was_key_pressed(m_exit_button_ptr->get_hotkey()))
    {
        m_exit_button_ptr->select();
    }
    if (k.was_key_released(m_exit_button_ptr->get_hotkey()))
    {
        m_exit_button_ptr->unselect();
        exit();
    }

    // Update
    m_play_button_ptr->update();
    m_exit_button_ptr->update();
}

void main_menu::draw(sf::RenderWindow& window)
{
    m_play_button_ptr->draw(window);
    m_exit_button_ptr->draw(window);
}

void main_menu::play()
{
    if (m_cafemoi)
        m_cafemoi->play();
}

void main_menu::exit()
{
    if (m_cafemoi)
        m_cafemoi->exit();
}
