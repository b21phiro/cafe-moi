#include <iostream>
#include "Cafemoi.h"

int main()
{

    try
    {
        Cafemoi game(sf::RenderWindow(sf::VideoMode({ 1280, 720 }), "Cafe Moi" ));
        game.start();
    } catch (std::runtime_error error)
    {
        std::cerr << "[ Error ] " <<  error.what() << "\n";
    }

    return 0;
}
