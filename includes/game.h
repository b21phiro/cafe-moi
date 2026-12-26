#ifndef CAFEMOI_GAME_H
#define CAFEMOI_GAME_H

namespace sf { class RenderWindow; }

class pointer;
class cafemoi;

class game
{
public:

    game();
    ~game();

    void initialize_game(cafemoi& cafemoi);
    void update(const pointer& p);
    void draw(sf::RenderWindow& window);

private:

    cafemoi* m_cafemoi;

};

#endif
