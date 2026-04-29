#pragma once

#include "AerialEnemy.h"

// FlyingFoogaFoog — patrols on ground for a few seconds, then takes flight
// in 8 directions for a few seconds, then lands. Inherits Enemy → AerialEnemy.
class FlyingFoogaFoog : public AerialEnemy {
public:
    explicit FlyingFoogaFoog(ColorVariant variant);
    const char* typeName() const override { return "FlyingFoogaFoog"; }

    const char* sheetName() const override;
    std::size_t idleFrameIndex()    const override { return 0; }
    std::size_t walkStartIndex()    const override { return 0; }
    std::size_t walkFrameCount()    const override { return 4; }
    std::size_t encasedFrameIndex() const override { return 6; }
};
