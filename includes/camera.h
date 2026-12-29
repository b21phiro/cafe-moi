#ifndef CAFEMOI_CAMERA_H
#define CAFEMOI_CAMERA_H

#include <SFML/Graphics.hpp>

class camera
{
public:

    camera();

    void initialize();

    void update();

    sf::View& get_view();

private:

    sf::View m_view;

};

#endif
