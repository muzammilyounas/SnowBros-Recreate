#include "Knife.h"

#include "../../core/Constants.h"
#include "../../levels/World.h"

Knife::Knife(Vec2 pos, Vec2 dir, float speed) : Projectile(pos, dir, speed) {
    size_ = { 14.f, 6.f };
}

void Knife::update(float dt, World&) {
    pos_ += vel_ * dt;
    if (pos_.x < -50.f || pos_.x > constants::PLAY_W + 50.f
     || pos_.y < -50.f || pos_.y > constants::PLAY_H + 50.f) {
        alive_ = false;
    }
}
