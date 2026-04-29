#include "Tornado.h"

#include "../../levels/World.h"
#include "../../util/Rng.h"
#include "../projectiles/Knife.h"
#include "../Player.h"

Tornado::Tornado(ColorVariant variant) : FlyingFoogaFoog(variant) {
    setPointRange(300, 1200);
    flightSpeed_ = 220.f;
}

const char* Tornado::sheetName() const {
    switch (variant_) {
        case ColorVariant::Red:    return "Tornado_Red.png";
        case ColorVariant::Green:  return "Tornado_Red.png";
        case ColorVariant::Blue:   return "Tornado_Blue.png";
        case ColorVariant::Purple: return "Tornado_Blue.png";
    }
    return "Tornado_Red.png";
}

void Tornado::flightStep(float dt, World& world) {
    flightDirTimer_ -= dt;
    if (flightDirTimer_ <= 0.f) {
        flightDirTimer_ = Rng::floatRange(0.4f, 1.2f);
        float ang = Rng::floatRange(0.f, 6.2832f);
        flightDir_ = { std::cos(ang), std::sin(ang) };
    }
    float speed = flightSpeed_ * speedMul_ * Rng::floatRange(0.6f, 1.6f);
    vel_ = { flightDir_.x * speed, flightDir_.y * speed };
    pos_ += vel_ * dt;
    AerialEnemy::flightStep(0.f, world);

    knifeCooldown_ -= dt;
    if (knifeCooldown_ <= 0.f && world.playerCount() > 0) {
        knifeCooldown_ = Rng::floatRange(2.0f, 4.0f);
        Player* p = world.player(0);
        Vec2 dir = (p->position() - pos_).normalized();
        if (dir.lengthSq() > 0.001f) {
            world.spawnProjectile(new Knife(
                pos_ + Vec2{ size_.x * 0.5f, size_.y * 0.5f },
                dir,
                320.f * variantStats(variant_).projectileSpeedMul));
        }
    }
}
