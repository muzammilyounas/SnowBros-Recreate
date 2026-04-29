#pragma once

#include "../Entity.h"
#include "SnowballState.h"

class Player;
class Enemy;

// Snowball — the game's central projectile/weapon. Drives a Strategy state
// machine through Flying → Encasing → EncasedResting → Rolling → Breaking
// Free. Public mutators are used by the state implementations to drive the
// transitions; gameplay code only calls Snowball::throwFrom() / kick().
class Snowball : public Entity {
public:
    Snowball(Vec2 spawn, bool facingRight, float distanceBudget);
    ~Snowball() override;

    void update(float dt, World& world) override;
    void draw(sf::RenderWindow& window,
              bool debugHitboxes, bool debugFull) const override;

    HitBox hitbox() const override;
    const char* typeName() const override { return "Snowball"; }

    // Mutators used by states.
    void setState(SnowballState* next, World& world);
    void setRadius(float r)                    { radius_ = r; }
    void attachTo(Enemy* enemy)                { attachedEnemy_ = enemy; }
    Enemy* attachedEnemy() const               { return attachedEnemy_; }
    bool   facingRight() const                 { return facingRight_; }
    float  distanceBudget() const              { return distanceBudget_; }
    float  radius() const                      { return radius_; }
    int    chainCount() const                  { return chainCount_; }
    void   addChain()                          { chainCount_ += 1; }
    Player* owner() const                      { return owner_; }
    void    setOwner(Player* p)                { owner_ = p; }

    // External triggers from gameplay.
    void kick(bool toRight);

    bool isFlying()  const;
    bool isEncasing() const;
    bool isEncased()  const;     // Resting or Rolling
    bool isResting()  const;
    bool isRolling()  const;

private:
    SnowballState* state_ = nullptr;
    float          radius_ = 14.f;
    bool           facingRight_ = true;
    float          distanceBudget_;
    Enemy*         attachedEnemy_ = nullptr;
    int            chainCount_ = 0;
    Player*        owner_ = nullptr;
};
