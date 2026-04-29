#pragma once

#include "Projectile.h"

// Rocket — Gamakichi's main attack. Travels in a straight line and explodes
// on contact with a platform or the player; the explosion expands its
// hitbox briefly before it dies.
class Rocket : public Projectile {
public:
    Rocket(Vec2 pos, Vec2 dir, float speed);
    void update(float dt, World& world) override;
    void draw(sf::RenderWindow& window, bool debugHitboxes, bool debugFull) const override;
    const char* typeName() const override { return "Rocket"; }

    bool exploding() const { return exploding_; }

private:
    bool  exploding_ = false;
    float explosionTimer_ = 0.f;
};
