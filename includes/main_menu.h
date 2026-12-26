#ifndef CAFEMOI_MAIN_MENU_H
#define CAFEMOI_MAIN_MENU_H

#include "button.h"
#include "keyboard.h"

class cafemoi;

namespace sf { class RenderWindow; }

class main_menu
{
public:

    main_menu();

    ~main_menu();

    void initialize_main_menu(cafemoi& cafemoi);

    void update(const pointer& p, keyboard& k);
    void draw(sf::RenderWindow& window);

    void play();
    void exit();

private:

    cafemoi* m_cafemoi;

    std::unique_ptr<button> m_play_button_ptr;
    std::unique_ptr<button> m_exit_button_ptr;

};

#endif
