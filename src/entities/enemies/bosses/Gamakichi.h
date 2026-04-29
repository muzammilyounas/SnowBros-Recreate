#pragma once

#include "Boss.h"

// Gamakichi — Level 10 final boss. Multi-phase artillery boss. Phases
// progress on HP thresholds: P1 (single-arm) → P2 (dual-arm alternating)
// → P3 (dual-arm + minion drops).
class Gamakichi : public Boss {
public:
    Gamakichi();
    const char* typeName() const override { return "Gamakichi"; }

    const char* sheetName() const override { return "Gamakichi.png"; }
    std::size_t idleFrameIndex()    const override { return 0; }
    std::size_t walkStartIndex()    const override { return 0; }
    std::size_t walkFrameCount()    const override { return 2; }
    std::size_t encasedFrameIndex() const override { return 1; }

    void aiUpdate(float dt, World& world) override;
};
