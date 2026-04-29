#pragma once

#include "Boss.h"

// Mogera — Level 5 boss. Stationary; cycles BossPhase pointers between Idle,
// Spawning (drops a MogeraChild), and Cooldown. HP threshold at 50% doubles
// spawn rate by transitioning into a faster phase.
class Mogera : public Boss {
public:
    Mogera();
    const char* typeName() const override { return "Mogera"; }

    const char* sheetName() const override { return "Mogera.png"; }
    std::size_t idleFrameIndex()    const override { return 0; }
    std::size_t walkStartIndex()    const override { return 0; }
    std::size_t walkFrameCount()    const override { return 3; }
    std::size_t encasedFrameIndex() const override { return 4; }
};
