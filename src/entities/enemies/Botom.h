#pragma once

#include "GroundEnemy.h"

// Botom — the basic ground enemy. Walks left/right across platforms with
// occasional random direction flips. Two snowball hits to encase by default
// (variant adjustments come from Enemy base).
class Botom : public GroundEnemy {
public:
    explicit Botom(ColorVariant variant);
    const char* typeName() const override { return "Botom"; }

    const char* sheetName() const override;
    std::size_t idleFrameIndex()    const override { return 1; }
    std::size_t walkStartIndex()    const override { return 4; }
    std::size_t walkFrameCount()    const override { return 3; }
    std::size_t encasedFrameIndex() const override { return 13; }
};
