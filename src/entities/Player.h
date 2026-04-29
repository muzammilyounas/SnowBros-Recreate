#pragma once

#include <SFML/Graphics/Sprite.hpp>
#include "Entity.h"
#include "InputBinding.h"
#include "Stats.h"
#include "SnowballLauncher.h"
#include "PowerUpController.h"
#include "Animator.h"

// Player — the controlled snowman character. Composition of Stats,
// InputBinding, and (later) SnowballLauncher / PowerUpController / Animator.
//
// Movement model: read horizontal axis from input, apply gravity, clamp
// to platforms via per-axis sweep in World::resolveCollisions. Jumping is
// edge-triggered on the bound jump key while onGround_.
//
// Two players co-exist by holding different InputBinding instances. There
// is no global keyboard polling inside Player — all input flows through the
// InputManager passed via World.
class Player : public Entity {
public:
    Player(InputBinding binding, int characterId, Vec2 spawn);
    ~Player() override;

    void update(float dt, World& world) override;
    void draw(sf::RenderWindow& window,
              bool debugHitboxes, bool debugFull) const override;

    const char* typeName() const override { return "Player"; }
    HitBox hitbox() const override;

    Stats&       stats()       { return stats_; }
    const Stats& stats() const { return stats_; }
    SnowballLauncher&  launcher()  { return launcher_; }
    PowerUpController& powerups()  { return powerups_; }
    const PowerUpController& powerups() const { return powerups_; }
    bool         facingRight() const { return facingRight_; }
    bool         onGround()    const { return onGround_; }
    const InputBinding& binding() const { return binding_; }

    // Called by World after collision resolution to inform the player whether
    // it landed on a platform this frame.
    void setOnGround(bool g) { onGround_ = g; }

    // Damage entry-point; consumed by enemy contact / projectile handlers.
    void takeDamage();
    bool isInvulnerable() const { return invulnTimer_ > 0.f; }

private:
    void initSprite(World& world);

    InputBinding      binding_;
    Stats             stats_;
    SnowballLauncher  launcher_;
    PowerUpController powerups_;
    Animator          animator_;
    mutable sf::Sprite* sprite_ = nullptr;
    bool              spriteInit_   = false;
    bool              facingRight_  = true;
    bool              onGround_     = false;
    float             invulnTimer_  = 0.f;
    float             respawnTimer_ = 0.f;
    float             throwBlinkTimer_ = 0.f;     // forces "throw" clip briefly after firing
};
