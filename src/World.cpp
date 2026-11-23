#include "World.h"
#include "AssetsManager.h"
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/RenderWindow.hpp>

#include "building/Building.h"

World::World(AssetsManager& assets)
    : m_assets(assets)
{

    m_building = Building({
        { "btl", "btm", "btm", "btm", "btm", "btm", "btm", "btm", "btm", "btm", "btm", "btr" },
        { "blm", "wp1", "wp1", "wp1", "wp1", "wp1", "wp1", "wp1", "wp1", "wp1", "wp1", "brm" },
        { "blm", "wp0", "wp0", "wp0", "wp0", "wp0", "wp0", "wp0", "wp0", "wp0", "wp0", "brm" },
        { "blm", "fw0", "fs0", "fs0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "brm" },
        { "blm", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "brm" },
        { "blm", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "brm" },
        { "blm", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "brm" },
        { "blm", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "brm" },
        { "blm", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "brm" },
        { "blm", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "brm" },
        { "blm", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "fw0", "brm" },
        { "bbl", "bbm", "bbm", "bbm", "bbm", "bbm", "bbm", "bbm", "bbm", "bbm", "bbm", "bbr" },
    }, assets);
    m_building.setSpawn(sf::Vector2i(4, 5));

    m_camera.setZoom(4.f);
    m_camera.setPosition(m_building.getCenterPosition());

    const int flowerPot = m_entities.createEntity();
    add<TagComponent>(flowerPot, "Misc");

    const int player = m_entities.createEntity();
    add<TagComponent>(player, "Player");
    add<SpeedComponent>(player);
    add<PositionComponent>(player);
    add<CollisionComponent>(player, sf::FloatRect({ 4.f, 13.f }, { 8.f, 3.f }));

    auto& playerSprite = add<AnimatedSpriteComponent>(player, sf::Sprite(assets.getTexture("sprite-atlas"), sf::IntRect({ 0, 0 }, { 16, 16 })));
    playerSprite.addAnimation("player-move-down", std::vector{
        sf::IntRect({ 0, 0 }, { 16, 16 }),
        sf::IntRect({ 16, 0 }, { 16, 16 }),
        sf::IntRect({ 0, 0 }, { 16, 16 }),
        sf::IntRect({ 32, 0 }, { 16, 16 }),
    });

    playerSprite.addAnimation("player-move-right", std::vector{
        sf::IntRect({ 0, 32 }, { 16, 16 }),
        sf::IntRect({ 16, 32 }, { 16, 16 }),
        sf::IntRect({ 0, 32 }, { 16, 16 }),
        sf::IntRect({ 32, 32 }, { 16, 16 }),
    });

    playerSprite.addAnimation("player-move-left", std::vector{
        sf::IntRect({ 0, 48 }, { 16, 16 }),
        sf::IntRect({ 16, 48 }, { 16, 16 }),
        sf::IntRect({ 0, 48 }, { 16, 16 }),
        sf::IntRect({ 32, 48 }, { 16, 16 }),
    });

    playerSprite.addAnimation("player-move-up", std::vector{
        sf::IntRect({ 0, 16 }, { 16, 16 }),
        sf::IntRect({ 16, 16 }, { 16, 16 }),
        sf::IntRect({ 0, 16 }, { 16, 16 }),
        sf::IntRect({ 32, 16 }, { 16, 16 }),
    });

}

void World::update(const sf::Time& delta)
{
    m_renderSystem.updateAnimations(m_entities, m_components, delta);
    m_moveSystem.process(m_entities, m_components, delta);
    m_collisionSystem.process(m_building, m_entities, m_components);
    m_spawnSystem.process(m_building, m_entities, m_components);
}

void World::input(InputManager& input)
{
    m_moveSystem.input(input, m_entities, m_components);
    m_camera.input(input);
    m_collisionSystem.input(input, m_entities, m_components, m_building);
}

void World::draw(sf::RenderWindow& window)
{
    window.setView(m_camera.getView());
    m_renderSystem.process(window, m_entities, m_components, m_building);
    m_camera.draw(window);
}

void World::applyGameSettings(GameSettings& gameSettings)
{
    m_camera.applyGameSettings(gameSettings);
}
