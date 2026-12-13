#ifndef CAFEMOI_GAME_STATE_H
#define CAFEMOI_GAME_STATE_H
#include "State.h"

class Cafemoi;

class GameState : public State
{

    Cafemoi& m_game;

public:

    explicit GameState(Cafemoi& game);

    void resume() override;

    void exit() override;

    void input() override;

    void update() override;
};

#endif