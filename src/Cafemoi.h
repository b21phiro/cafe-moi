#ifndef CAFEMOI_CAFEMOI_H
#define CAFEMOI_CAFEMOI_H

#include <SFML/Graphics/RenderWindow.hpp>

class Cafemoi
{

public:

    explicit Cafemoi(sf::RenderWindow&& window);

    void start();

private:

    sf::RenderWindow m_window;

};

#endif
