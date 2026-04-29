#pragma once

#include "GroundEnemy.h"

// Iceberg — custom enemy. Stationary, low encase threshold; on encase,
// shatters into two Botoms. Demonstrates an Enemy that mutates the World
// on death rather than simply dying.
class Iceberg : public GroundEnemy {
public:
    explicit Iceberg(ColorVariant variant);
    const char* typeName() const override { return "Iceberg"; }

    // No dedicated iceberg art exists; we reuse the encased Botom_Blue
    // frame as a frosty block stand-in.
    const char* sheetName() const override { return "Botom_Blue.png"; }
    std::size_t idleFrameIndex()    const override { return 6; }
    std::size_t walkStartIndex()    const override { return 6; }
    std::size_t walkFrameCount()    const override { return 1; }
    std::size_t encasedFrameIndex() const override { return 8; }

    void onEncased(World& world) override;

protected:
    void aiUpdate(float dt, World& world) override;
};
