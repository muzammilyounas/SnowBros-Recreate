#pragma once

#include "FlyingFoogaFoog.h"

// Tornado — extends FlyingFoogaFoog with variable flight speeds and a knife
// projectile thrown at the player at intervals. Inheritance depth: Tornado →
// FlyingFoogaFoog → AerialEnemy → Enemy.
class Tornado : public FlyingFoogaFoog {
public:
    explicit Tornado(ColorVariant variant);
    const char* typeName() const override { return "Tornado"; }

    const char* sheetName() const override;
    std::size_t idleFrameIndex()    const override { return 0; }
    std::size_t walkStartIndex()    const override { return 1; }
    std::size_t walkFrameCount()    const override { return 3; }
    std::size_t encasedFrameIndex() const override { return 5; }

protected:
    void flightStep(float dt, World& world) override;

private:
    float knifeCooldown_ = 0.f;
};
