#include "GroundEnemy.h"

#include "../../core/Constants.h"
#include "../../levels/World.h"
#include "../../util/Rng.h"
#include "../Platform.h"

GroundEnemy::GroundEnemy(ColorVariant variant, int hitsToEncase, float baseSpeed)
    : Enemy(variant, hitsToEncase), baseSpeed_(baseSpeed) {
    vel_.x = (Rng::chancePercent(50) ? -1.f : 1.f) * baseSpeed_ * speedMul_;
}

void GroundEnemy::aiUpdate(float dt, World& world) {
    patrolStep(dt, world);
}

void GroundEnemy::patrolStep(float dt, World& world) {
    dirChangeTimer_ -= dt;
    if (dirChangeTimer_ <= 0.f) {
        dirChangeTimer_ = Rng::floatRange(1.5f, 4.0f);
        if (Rng::chancePercent(20)) vel_.x = -vel_.x;
    }

    applyGravity(dt);

    // Edge detect: if standing on ground and the floor in front of feet has
    // no platform, turn around.
    if (onGround_ && std::abs(vel_.x) > 0.001f) {
        float probeX = (vel_.x > 0.f) ? pos_.x + size_.x + 4.f : pos_.x - 4.f;
        float probeY = pos_.y + size_.y + 4.f;
        bool floorAhead = false;
        for (std::size_t i = 0; i < world.platformCount(); ++i) {
            HitBox pb = world.platform(i)->hitbox();
            if (probeX >= pb.x && probeX <= pb.right()
             && probeY >= pb.y && probeY <= pb.bottom()) {
                floorAhead = true; break;
            }
        }
        if (!floorAhead) vel_.x = -vel_.x;
    }

    Vec2 prePos = pos_;
    world.moveAndCollide(*this, dt);
    onGround_ = (pos_.y == prePos.y + vel_.y * dt) ? false : (vel_.y == 0.f);
    // Approx onGround from y-clamp by World; refined by checking vel_.y after collision.
    onGround_ = (vel_.y == 0.f && prePos.y + size_.y <= constants::PLAY_H);

    // If a wall stopped us, flip direction.
    if (vel_.x == 0.f) {
        vel_.x = (facingRight_ ? -1.f : 1.f) * baseSpeed_ * speedMul_;
    }
    faceFromVel();
}
