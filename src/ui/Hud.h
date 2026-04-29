#pragma once

#include <SFML/Graphics/RenderWindow.hpp>

class World;
class GameApp;

// Hud — 2-player aware in-game overlay. Reads scores/lives/gems from each
// Player's Stats and renders text columns. Boss bar appears only when
// world->boss() returns non-null.
class Hud {
public:
    void draw(sf::RenderWindow& window, GameApp& app, World& world,
              int levelNumber, int totalLevels) const;
};
