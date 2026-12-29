#include "camera.h"
#include <iostream>

camera::camera()
{
}

void camera::initialize()
{
    std::cout << "[ camera::initialize() ] initializing camera\n";
    m_view.setSize({ 256, 144 });
    m_view.setCenter({ 0, 0 });
}

void camera::update()
{

}

sf::View& camera::get_view()
{
    return m_view;
}