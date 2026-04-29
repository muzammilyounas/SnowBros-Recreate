#pragma once

#include <string>
#include "../util/DynArray.h"
#include "../entities/enemies/ColorVariant.h"
#include "../util/Vec2.h"

// Plain-old-data parsed from data/levels/level_NN.txt. Not coupled to SFML
// or to any concrete enemy classes — those instantiations happen via
// EnemyFactory once a config is in hand.
struct LevelConfig {
    int          number = 0;             // 1-based
    std::string  theme;
    std::string  background;
    std::string  music;
    float        gravity = 1500.f;
    std::string  boss;                   // "none" | "mogera" | "gamakichi"

    struct PlatformDef {
        float x, y, w, h;
    };
    DynArray<PlatformDef> platforms;

    struct EnemyDef {
        std::string  type;
        ColorVariant variant;
        Vec2         pos;
    };
    DynArray<EnemyDef> enemies;
};
