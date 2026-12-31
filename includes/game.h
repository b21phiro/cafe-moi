#ifndef CAFEMOI_GAME_H
#define CAFEMOI_GAME_H

#include "camera.h"
#include "component_manager.h"
#include "entity_manager.h"
#include "systems/movement_system.h"
#include "systems/render_system.h"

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
    void update(pointer& p, keyboard& k);
    void draw(sf::RenderWindow& window);

    void play();
    void exit();

    entity create_entity();
    void remove_entity(entity e);

private:

    cafemoi* m_cafemoi;

    camera m_camera;

    entity_manager m_entity_manager;
    component_manager m_component_manager;

    render_system m_render_system;
    movement_system m_movement_system;

    sf::Clock m_clock;

    void load_game_textures();

    void initialize_player();
    void handle_player_input(keyboard& k);

};

#endif
