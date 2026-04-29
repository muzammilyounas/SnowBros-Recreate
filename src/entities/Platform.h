#pragma once

#include "Entity.h"

// Platform — a static, solid floor segment. Players land on its top surface,
// snowballs roll along it, enemies turn around at its edges. No movement;
// update() is a no-op.
class Platform : public Entity {
public:
    Platform(float x, float y, float w, float h);

    void update(float dt, World& world) override;
    void draw(sf::RenderWindow& window,
              bool debugHitboxes, bool debugFull) const override;

    const char* typeName() const override { return "Platform"; }
    HitBox hitbox() const override { return { pos_.x, pos_.y, size_.x, size_.y }; }

private:
    Vec2 size_;
};
