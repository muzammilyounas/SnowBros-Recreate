#pragma once

#include <string>
#include "ColorVariant.h"
#include "../../util/Vec2.h"

class Enemy;

// EnemyFactory — FACTORY pattern. The only place in the codebase that knows
// concrete enemy types. LevelLoader passes a string type name and a variant
// hint; the factory returns an Enemy* with the spawn position set.
class EnemyFactory {
public:
    // Returns nullptr if the type name is unknown. Caller takes ownership.
    static Enemy* create(const std::string& type, ColorVariant variant, Vec2 spawnPos);
};
