#ifndef CAFEMOI_CAFEMOI_H
#define CAFEMOI_CAFEMOI_H

#include <SFML/Graphics/RenderWindow.hpp>
#include "State/State.h"

class Cafemoi : public State
{

public:

    explicit Cafemoi(sf::RenderWindow&& window);

    void start();

    void setState(std::unique_ptr<State> newState);

    void resume() override;

    void exit() override;

    void exitToDesktop();

    void input() override;

    void update() override;

private:

    std::unique_ptr<State> m_state;
    void init();

    sf::RenderWindow m_window;
    void initWindow();

};

#endif
