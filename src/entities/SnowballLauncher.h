#pragma once

#include "../util/Vec2.h"

class World;
class Player;

// SnowballLauncher — composition member of Player. Tracks per-player throw
// cooldown and spawns Snowballs into the World.
class SnowballLauncher {
public:
    void update(float dt);
    bool canThrow() const;
    void throwFrom(World& world, Player& player);

private:
    float cooldown_ = 0.f;
};
