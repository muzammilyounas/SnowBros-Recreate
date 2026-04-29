#include "SnowballLauncher.h"

#include "snowball/Snowball.h"
#include "Player.h"
#include "../core/Constants.h"
#include "../levels/World.h"

void SnowballLauncher::update(float dt) {
    if (cooldown_ > 0.f) cooldown_ -= dt;
}

bool SnowballLauncher::canThrow() const {
    return cooldown_ <= 0.f;
}

void SnowballLauncher::throwFrom(World& world, Player& player) {
    if (cooldown_ > 0.f) return;
    cooldown_ = constants::SNOWBALL_THROW_COOLDOWN;
    bool right = player.facingRight();
    Vec2 origin = player.position()
                + Vec2{ right ? constants::PLAYER_W : -constants::SNOWBALL_W,
                        constants::PLAYER_H * 0.3f };
    float dist = player.stats().fullScreenWrap ? constants::PLAY_W
                                               : constants::SNOWBALL_RANGE_DEFAULT;
    auto* sb = new Snowball(origin, right, dist);
    sb->setOwner(&player);
    world.spawnSnowball(sb);
}
