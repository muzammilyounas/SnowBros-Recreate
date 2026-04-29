#pragma once

#include "Enemy.h"

// GroundEnemy — abstract intermediate. Walks horizontally on platforms,
// turns around at edges or when blocked. Subclasses (Botom, Iceberg)
// override aiUpdate() if they want different patrol behaviour.
class GroundEnemy : public Enemy {
public:
    GroundEnemy(ColorVariant variant, int hitsToEncase, float baseSpeed);

protected:
    void aiUpdate(float dt, World& world) override;

    // Subclasses can override these to customise patrol behaviour. Default
    // implementation random-walks with edge-turn.
    virtual void patrolStep(float dt, World& world);

    float baseSpeed_;
    float dirChangeTimer_ = 0.f;
};
