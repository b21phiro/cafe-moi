#ifndef CAFEMOI_CAFEMOI_H
#define CAFEMOI_CAFEMOI_H

#include "State.h"
#include "SFML/Graphics/RenderWindow.hpp"

class Cafemoi
{
public:

    Cafemoi();

    void start();

private:

    State m_currentState;

    sf::RenderWindow m_window;

};

#endif
