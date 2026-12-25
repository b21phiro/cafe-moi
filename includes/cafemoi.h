#ifndef CAFEMOI_CAFEMOI_H
#define CAFEMOI_CAFEMOI_H

#include <memory>
#include <SFML/Graphics.hpp>

class cafemoi
{
public:

    cafemoi();

    void start();

    void exit();

private:

    bool m_isRunning;

    std::unique_ptr<sf::RenderWindow> m_windowPtr;

    void update();

    void draw();

};

#endif
