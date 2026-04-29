#pragma once

#include "../GroundEnemy.h"

// MogeraChild — straight-line minion spawned by Mogera. Walks in its initial
// horizontal direction without turning at edges; dies on wall contact or by
// snowball encase like any other GroundEnemy.
class MogeraChild : public GroundEnemy {
public:
    explicit MogeraChild(ColorVariant variant, float xVelocity);
    const char* typeName() const override { return "MogeraChild"; }

    // Reuse minion frames from the right-hand side of the Mogera sheet.
    const char* sheetName() const override { return "Mogera.png"; }
    std::size_t idleFrameIndex()    const override { return 5; }
    std::size_t walkStartIndex()    const override { return 5; }
    std::size_t walkFrameCount()    const override { return 5; }
    std::size_t encasedFrameIndex() const override { return 11; }

protected:
    void patrolStep(float dt, World& world) override;
};
