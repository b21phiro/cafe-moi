#ifndef CAFEMOI_MAIN_MENU_STATE_H
#define CAFEMOI_MAIN_MENU_STATE_H

#include "State.h"

class Cafemoi;

class MainMenuState : public State
{

    Cafemoi& m_game;

public:

    explicit MainMenuState(Cafemoi& game);

    void resume() override;

    void exit() override;

    void input() override;

    void update() override;

};

#endif
