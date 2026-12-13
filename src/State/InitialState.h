#ifndef CAFEMOI_INITIAL_STATE_H
#define CAFEMOI_INITIAL_STATE_H

#include "State.h"

class Cafemoi;

class InitialState : public State
{

    Cafemoi& m_game;

public:

    explicit InitialState(Cafemoi& game);

    void resume() override;

    void exit() override;

    void input() override;

    void update() override;

};

#endif
