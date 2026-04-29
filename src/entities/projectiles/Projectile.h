#pragma once

#include "../Entity.h"

// Projectile — abstract base for hostile projectiles (Knife, Rocket). All
// projectiles damage the player on contact and despawn on screen exit.
class Projectile : public Entity {
public:
    Projectile(Vec2 pos, Vec2 dir, float speed);

    HitBox hitbox() const override { return { pos_.x, pos_.y, size_.x, size_.y }; }
    void   draw(sf::RenderWindow& window, bool debugHitboxes, bool debugFull) const override;

    virtual int   damage() const { return 1; }

protected:
    Vec2 size_ = { 12.f, 6.f };
};
