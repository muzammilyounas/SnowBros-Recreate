#include "MogeraChild.h"

#include <cmath>
#include "../../../core/Constants.h"
#include "../../../levels/World.h"

MogeraChild::MogeraChild(ColorVariant variant, float xVelocity)
    : GroundEnemy(variant, /*hitsToEncase=*/1, /*baseSpeed=*/std::abs(xVelocity)) {
    size_ = { 24.f, 24.f };
    setPointRange(50, 200);
    vel_.x = xVelocity;
}

void MogeraChild::patrolStep(float dt, World& world) {
    applyGravity(dt);
    world.moveAndCollide(*this, dt);
    onGround_ = (vel_.y == 0.f);
    if (vel_.x == 0.f || pos_.x <= 0.f || pos_.x + size_.x >= constants::PLAY_W) {
        alive_ = false;
    }
}
