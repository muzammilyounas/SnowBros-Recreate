#pragma once

class Boss;
class World;

// BossPhase — STATE pattern. Each boss owns a current BossPhase pointer that
// it delegates update() to. Phases swap when health thresholds are crossed.
class BossPhase {
public:
    virtual ~BossPhase() = default;
    virtual void onEnter(Boss&)                         {}
    virtual void update(Boss&, float dt, World& world) = 0;
    virtual void onExit (Boss&)                         {}
    virtual const char* name() const = 0;
};
