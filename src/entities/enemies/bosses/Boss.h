#pragma once

#include "../Enemy.h"
#include "BossPhase.h"

// Boss — abstract intermediate that adds HP, an active BossPhase pointer
// (State pattern), and currency-on-defeat hooks. Concrete bosses are Mogera
// and Gamakichi.
class Boss : public Enemy {
public:
    Boss(int maxHp, int gemReward, int scoreReward);
    ~Boss() override;

    void aiUpdate(float dt, World& world) override;

    int  maxHp()  const { return maxHp_; }
    int  hp()     const { return hp_; }
    void damage(int amount, World& world);

    int  gemReward()   const { return gemReward_; }
    int  scoreReward() const { return scoreReward_; }
    bool isDefeated()  const { return hp_ <= 0; }

    void setPhase(BossPhase* nextPhase, World& world);
    BossPhase* phase() const { return phase_; }

protected:
    virtual void onDefeated(World& world);

    int        maxHp_;
    int        hp_;
    int        gemReward_;
    int        scoreReward_;
    BossPhase* phase_ = nullptr;
};
