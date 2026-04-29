#include "AerialEnemy.h"

#include "../../core/Constants.h"
#include "../../levels/World.h"
#include "../../util/Rng.h"
#include "../Platform.h"

AerialEnemy::AerialEnemy(ColorVariant variant, int hitsToEncase,
                         float groundSpeed, float flightDuration, float groundDuration)
    : Enemy(variant, hitsToEncase),
      flightDuration_(flightDuration),
      groundDuration_(groundDuration),
      groundSpeed_(groundSpeed) {
    vel_.x = (Rng::chancePercent(50) ? -1.f : 1.f) * groundSpeed_ * speedMul_;
    phaseTimer_ = groundDuration_;
}

void AerialEnemy::aiUpdate(float dt, World& world) {
    phaseTimer_ -= dt;
    if (phaseTimer_ <= 0.f) {
        if (phase_ == Phase::Ground) {
            phase_ = Phase::Flying;
            phaseTimer_ = flightDuration_;
            flightDirTimer_ = 0.f;
        } else {
            phase_ = Phase::Ground;
            phaseTimer_ = groundDuration_;
            vel_.x = (facingRight_ ? 1.f : -1.f) * groundSpeed_ * speedMul_;
        }
    }
    if (phase_ == Phase::Ground) groundStep(dt, world);
    else                          flightStep(dt, world);
}

void AerialEnemy::groundStep(float dt, World& world) {
    applyGravity(dt);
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
    world.moveAndCollide(*this, dt);
    onGround_ = (vel_.y == 0.f);
    faceFromVel();
}

void AerialEnemy::flightStep(float dt, World& world) {
    flightDirTimer_ -= dt;
    if (flightDirTimer_ <= 0.f) {
        flightDirTimer_ = Rng::floatRange(0.6f, 1.4f);
        float ang = Rng::floatRange(0.f, 6.2832f);
        flightDir_ = { std::cos(ang), std::sin(ang) };
    }
    vel_ = { flightDir_.x * flightSpeed_ * speedMul_,
             flightDir_.y * flightSpeed_ * speedMul_ };
    pos_ += vel_ * dt;
    // Bounce off play-area edges so flying enemies stay onscreen.
    if (pos_.x < 0.f)                                       { pos_.x = 0.f;                                     flightDir_.x = -flightDir_.x; }
    if (pos_.x + size_.x > constants::PLAY_W)               { pos_.x = constants::PLAY_W - size_.x;             flightDir_.x = -flightDir_.x; }
    if (pos_.y < 0.f)                                       { pos_.y = 0.f;                                     flightDir_.y = -flightDir_.y; }
    if (pos_.y + size_.y > constants::PLAY_H - 40.f)        { pos_.y = constants::PLAY_H - 40.f - size_.y;      flightDir_.y = -flightDir_.y; }
    faceFromVel();
}
