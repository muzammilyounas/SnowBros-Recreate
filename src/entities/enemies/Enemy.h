#pragma once

#include <SFML/Graphics/Sprite.hpp>
#include "../Entity.h"
#include "../Animator.h"
#include "ColorVariant.h"

class Snowball;

// Abstract Enemy base. Owns the encase progress shared by all standard enemies
// and the variant-derived stats. Concrete subclasses override aiUpdate() for
// per-class behaviour and onSnowballHit/onEncased for kill mechanics.
class Enemy : public Entity {
public:
    Enemy(ColorVariant variant, int hitsToEncase);
    ~Enemy() override;

    void update(float dt, World& world) override;
    void draw(sf::RenderWindow& window,
              bool debugHitboxes, bool debugFull) const override;

    HitBox hitbox() const override;

    bool         onSnowballHit(World& world);
    virtual void onEncased(World& world);
    bool         isEncased()  const { return encased_; }
    bool         isStunned()  const { return stunTimer_ > 0.f || encased_; }

    int          pointValueRandom() const;
    void         setPointRange(int lo, int hi) { pointLow_ = lo; pointHigh_ = hi; }

    ColorVariant variant() const { return variant_; }

    // Subclasses identify which sheet they render from. Empty string means
    // the enemy has no sprite and falls back to a coloured rectangle.
    virtual const char* sheetName() const { return ""; }

    // Default range of frame indices used to populate clips. Subclasses
    // override only if their sheet layout differs from the standard
    // Botom-style organisation.
    virtual std::size_t idleFrameIndex()   const { return 0; }
    virtual std::size_t walkStartIndex()   const { return 0; }
    virtual std::size_t walkFrameCount()   const { return 4; }
    virtual std::size_t encasedFrameIndex() const { return 0; }

protected:
    virtual void aiUpdate(float dt, World& world) = 0;

    void applyGravity(float dt);
    void faceFromVel();
    void initSprite(World& world);
    void chooseAnimationClip();
    void drawSprite(sf::RenderWindow& window) const;

    ColorVariant variant_;
    float        speedMul_       = 1.f;
    int          hitsToEncase_   = 1;
    int          encaseHits_     = 0;
    bool         encased_        = false;
    float        encaseFreeTimer_= 0.f;
    float        stunTimer_      = 0.f;
    bool         facingRight_    = true;
    bool         onGround_       = false;

    Vec2         size_           = { 32.f, 32.f };

    int          pointLow_       = 100;
    int          pointHigh_      = 500;

    Animator     animator_;
    mutable sf::Sprite* sprite_  = nullptr;
    bool         spriteInit_     = false;
};
