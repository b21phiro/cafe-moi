#include "cafemoi.h"
#include <iostream>
#include "data_file.h"
#include "game_states.h"
#include "resource_manager.h"

// Global

unsigned int cafemoi::g_window_width = 0;
unsigned int cafemoi::g_window_height = 0;

// Instance

cafemoi::cafemoi()
    : m_is_running(false)
    , m_window_ptr(nullptr)
    , m_main_menu_ptr(nullptr)
    , m_game_ptr(nullptr)
    , m_current_state(e_initial)
    , m_is_changing_state(false)
{

    // Initialize globals
    resource_manager::load_font("resources/fonts/Pixellari.ttf");
    if (resource_manager::has_error())
    {
        std::cerr << resource_manager::error_message() << "\n";
        throw;
    }

    // Load window settings
    data_file window_settings;
    window_settings.load_from_file("resources/data/window-settings.txt");
    if (!window_settings.load_success())
    {
        std::cout << window_settings.error_message() << "\n";
        throw;
    }

    // Initialize window
    auto window_title = window_settings.get_string("window_title");
    auto window_width = window_settings.get_int("window_width");
    auto window_height = window_settings.get_int("window_height");
    m_window_ptr = std::make_unique<sf::RenderWindow>(
        sf::VideoMode({
            static_cast<unsigned int>(window_width),
            static_cast<unsigned int>(window_height)}),
            window_title);

    g_window_width = m_window_ptr->getSize().x;
    g_window_height = m_window_ptr->getSize().y;

}

void cafemoi::start()
{
    std::cout << "[ cafemoi::start() ] starting game\n";

    set_state(e_main_menu);

    // Renderer
    m_is_running = true;
    while (m_is_running)
    {
        while (const std::optional event = m_window_ptr->pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                m_is_running = false;
            }
        }
        input();
        update();
        draw();
    }

    cleanup();

}

void cafemoi::cleanup()
{
    std::cout << "[ cafemoi::cleanup() ] cleaning up before exit\n";
    leave_state(m_current_state);
    resource_manager::release_all_resources();
    m_window_ptr.reset();
}

void cafemoi::play()
{
    switch (m_current_state)
    {
        case e_main_menu:
            std::cout << "[ cafemoi::play() ] entering game\n";
            set_state(e_game);
            break;
        case e_game:
        default:
            std::cout << "[ cafemoi::play() ] not implemented for this state\n";
            break;
    }
}

void cafemoi::exit()
{
    switch (m_current_state)
    {
        case e_game:
            std::cout << "[ cafemoi::exit() ] exiting to main menu\n";
            set_state(e_main_menu);
            break;
        case e_initial:
        case e_main_menu:
            std::cout << "[ cafemoi::exit() ] exiting to desktop\n";
            m_is_running = false;
            break;
        default:
            std::cout << "[ cafemoi::exit() ] not implemented for this state\n";
            break;
    }
}

void cafemoi::input()
{
    if (m_is_changing_state) return;
    m_keyboard.update();
    m_pointer.update(*m_window_ptr);
}

void cafemoi::update()
{

    if (m_is_changing_state)
    {
        initialize_state(m_next_state);
        leave_state(m_current_state);
        enter_state(m_next_state);
        m_is_changing_state = false;
        return;
    }

    switch (m_current_state)
    {
        case e_main_menu:
            m_main_menu_ptr->update(m_pointer, m_keyboard);
            break;
        case e_game:
            m_game_ptr->update(m_pointer, m_keyboard);
            break;
        default:
            break;
    }

}

void cafemoi::draw()
{
    if (m_is_changing_state) return;
    m_window_ptr->clear(sf::Color::Black);

    switch (m_current_state)
    {
        case e_main_menu:
            m_main_menu_ptr->draw(*m_window_ptr);
            break;
        case e_game:
            m_game_ptr->draw(*m_window_ptr);
            break;
        default:
            break;
    }

    m_window_ptr->display();
}

void cafemoi::set_state(const game_states state_enum)
{
    std::cout << "[ cafemoi::set_state() ] changing state\n";
    m_is_changing_state = true;
    m_next_state = state_enum;
}

void cafemoi::enter_state(const game_states state_enum)
{
    switch (state_enum)
    {
        case e_main_menu:
            std::cout << "[ cafemoi::enter_state() ] entering main menu\n";
            m_current_state = e_main_menu;
            break;
        case e_game:
            std::cout << "[ cafemoi::enter_state() ] entering game\n";
            m_current_state = e_game;
            break;
        default:
            std::cout << "[ cafemoi::enter_state() ] unknown state\n ]";
            throw;
    }

}

void cafemoi::leave_state(const game_states state_enum)
{
    switch (state_enum)
    {
        case e_main_menu:
            std::cout << "[ cafemoi::enter_state() ] leaving main menu\n";
            m_main_menu_ptr.reset();
            break;
        case e_initial:
            std::cout << "[ cafemoi::enter_state() ] leaving initial state\n";
            break;
        case e_game:
            std::cout << "[ cafemoi::enter_state() ] leaving game\n";
            m_game_ptr.reset();
            break;
        default:
            std::cout << "[ cafemoi::leave_state() ] unknown state\n ]";
            break;
    }
}

void cafemoi::initialize_state(const game_states state_enum)
{
    switch (state_enum)
    {
        case e_main_menu:
            std::cout << "[ cafemoi::initialize_state() ] initializing main menu\n";
            m_main_menu_ptr = std::make_unique<main_menu>();
            m_main_menu_ptr->initialize_main_menu(*this);
            break;
        case e_game:
            std::cout << "[ cafemoi::initialize_state() ] initializing game\n";
            m_game_ptr = std::make_unique<game>();
            m_game_ptr->initialize_game(*this);
            break;
        default:
            std::cout << "[ cafemoi::initialize_state() ] unknown state\n ]";
            break;
    }
}

std::unique_ptr<sf::RenderWindow>& cafemoi::get_window()
{
    return m_window_ptr;
}
