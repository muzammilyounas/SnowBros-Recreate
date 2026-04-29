#pragma once

#include "Projectile.h"

// Knife — a fast, straight-line projectile thrown by Tornados and (rarely)
// boss attacks. Travels in a fixed direction set at spawn time.
class Knife : public Projectile {
public:
    Knife(Vec2 pos, Vec2 dir, float speed);
    void update(float dt, World& world) override;
    const char* typeName() const override { return "Knife"; }
};
