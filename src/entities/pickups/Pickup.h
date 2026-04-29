#pragma once

#include <SFML/Graphics/Sprite.hpp>
#include "../Entity.h"

class Player;

// Pickup — abstract base for collectibles that drop from enemies, fall in
// bonus levels, or appear at level start (Star bonus). Subclasses override
// onCollect(Player&) for their specific effect; base handles gravity,
// despawn timer, sprite rendering from Items.png.
class Pickup : public Entity {
public:
    Pickup(Vec2 spawn, float lifetime = 8.f);
    ~Pickup() override;

    void update(float dt, World& world) override;
    void draw(sf::RenderWindow& window, bool debugHitboxes, bool debugFull) const override;

    HitBox hitbox() const override { return { pos_.x, pos_.y, size_.x, size_.y }; }

    virtual void onCollect(Player&, World&) = 0;
    virtual sf::Color iconColour() const { return sf::Color(255, 255, 255); }

    // Items.png frame index for this pickup type. Subclasses override.
    virtual std::size_t itemFrame() const { return 0; }

protected:
    void initSprite(World& world);

    Vec2  size_     = { 20.f, 20.f };
    float lifetime_ = 8.f;
    bool  applyGravity_ = true;

    mutable sf::Sprite* sprite_ = nullptr;
    bool  spriteInit_ = false;
};
