#pragma once

// Per-player gameplay state. Owned by Player, surfaced via Player::stats().
// Kept in its own type so HUD / shop / DB layers can read and mutate it
// without depending on the full Player class.
struct Stats {
    int   lives          = 2;
    int   score          = 0;
    int   gems           = 0;
    int   characterId    = 0;
    int   highScore      = 0;
    float speedMul       = 1.f;        // base 1.0; SpeedBoost sets 1.5

    // Persistent (until-level-end) flags toggled by SnowballPowerUp /
    // DistanceUp / level transitions.
    bool  oneHitEncase   = false;
    bool  fullScreenWrap = false;

    void reset() {
        lives = 2; score = 0; gems = 0;
        speedMul = 1.f;
        oneHitEncase = false;
        fullScreenWrap = false;
    }
};
