#pragma once

#include "Enemy.h"

// AerialEnemy — abstract intermediate. Combines a grounded patrol phase with
// timed flight phases. Subclasses (FlyingFoogaFoog, Tornado) override hooks
// to customise flight behaviour and projectile attacks.
class AerialEnemy : public Enemy {
public:
    AerialEnemy(ColorVariant variant, int hitsToEncase,
                float groundSpeed, float flightDuration, float groundDuration);

protected:
    enum class Phase { Ground, Flying };

    void aiUpdate(float dt, World& world) override;
    virtual void groundStep(float dt, World& world);
    virtual void flightStep(float dt, World& world);

    Phase  phase_           = Phase::Ground;
    float  phaseTimer_      = 0.f;
    float  flightDuration_  = 4.f;
    float  groundDuration_  = 5.f;
    float  groundSpeed_     = 80.f;
    float  flightSpeed_     = 140.f;
    Vec2   flightDir_       = { 0.f, 0.f };
    float  flightDirTimer_  = 0.f;
};
