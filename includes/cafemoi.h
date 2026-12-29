#ifndef CAFEMOI_CAFEMOI_H
#define CAFEMOI_CAFEMOI_H

#include <memory>
#include <SFML/Graphics.hpp>
#include "game_states.h"
#include "main_menu.h"
#include "game.h"
#include "keyboard.h"
#include "pointer.h"

class cafemoi
{
public:

    cafemoi();

    void start();
    void exit();
    void play();

    static unsigned int g_window_width;
    static unsigned int g_window_height;

    std::unique_ptr<sf::RenderWindow>& get_window();

private:

    bool m_is_running;

    std::unique_ptr<sf::RenderWindow> m_window_ptr;

    std::unique_ptr<main_menu> m_main_menu_ptr;
    std::unique_ptr<game> m_game_ptr;

    void input();
    void update();
    void draw();

    void cleanup();

    game_states m_current_state;
    game_states m_next_state;

    bool m_is_changing_state;
    void set_state(game_states state_enum);
    void initialize_state(game_states state_enum);
    void enter_state(game_states state_enum);
    void leave_state(game_states state_enum);

    pointer m_pointer;
    keyboard m_keyboard;

};

#endif
