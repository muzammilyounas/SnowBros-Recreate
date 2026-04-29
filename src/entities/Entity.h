#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include "../util/Vec2.h"
#include "../util/HitBox.h"

class World;

// Abstract base for every dynamic in-game object: Player, Enemy, Snowball,
// Projectile, Pickup, Platform. Entity owns the universal "where am I, am I
// alive" state and delegates per-class behaviour to update() / draw().
//
// Coordinate convention: pos_ is the top-left corner of the visual bounding
// box. The hitbox returned by hitbox() may be smaller than the visual sprite
// — see HitBoxComponent for the offset/size relative to pos_.
class Entity {
public:
    virtual ~Entity() = default;

    // Per-tick game-logic update. Called at fixed simulation rate.
    virtual void update(float dt, World& world) = 0;

    // Render. `debugHitboxes` and `debugFull` come from the GameApp toggles.
    virtual void draw(sf::RenderWindow& window,
                      bool debugHitboxes,
                      bool debugFull) const = 0;

    // Identity/labelling for the debug overlay.
    virtual const char* typeName() const = 0;

    Vec2  position() const { return pos_; }
    Vec2  velocity() const { return vel_; }
    bool  alive()    const { return alive_; }
    void  kill()           { alive_ = false; }
    virtual HitBox hitbox() const = 0;

    // Mutators used by World during physics resolution and by spawn helpers.
    // Intentionally simple setters — World needs to write pos/vel after a
    // collision sweep without resorting to friend or RTTI tricks.
    void setPosition(Vec2 p) { pos_ = p; }
    void setVelocity(Vec2 v) { vel_ = v; }

protected:
    Vec2 pos_   { 0.f, 0.f };
    Vec2 vel_   { 0.f, 0.f };
    bool alive_ { true };

    // Helper — draw the hitbox as a coloured outline. Used by every concrete
    // draw() when debug toggles are enabled.
    static void drawHitBox(sf::RenderWindow& window, const HitBox& box,
                           sf::Color colour);
};
