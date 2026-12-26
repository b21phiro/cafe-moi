#ifndef CAFEMOI_GAME_H
#define CAFEMOI_GAME_H

namespace sf { class RenderWindow; }

class keyboard;
class pointer;
class cafemoi;

class game
{
public:

    game();
    ~game();

    void initialize_game(cafemoi& cafemoi);
    void update(const pointer& p, keyboard& k);
    void draw(sf::RenderWindow& window);

    void play();
    void exit();

private:

    cafemoi* m_cafemoi;

};

#endif
