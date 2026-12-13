#ifndef CAFEMOI_CAFEMOI_H
#define CAFEMOI_CAFEMOI_H

#include <SFML/Graphics/RenderWindow.hpp>

#include "World.h"

class Cafemoi
{

public:

    explicit Cafemoi(sf::RenderWindow&& window);

    void start();

private:

    bool m_initializedSuccessfully;

    sf::RenderWindow m_window;
    void initWindow();

    std::unique_ptr<World> m_world;
    void initWorld();

};

#endif
