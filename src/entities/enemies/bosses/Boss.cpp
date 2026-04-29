#include "Boss.h"

#include "../../../levels/World.h"
#include "../../Player.h"

Boss::Boss(int maxHp, int gemReward, int scoreReward)
    : Enemy(ColorVariant::Red, /*hitsToEncase=*/9999),
      maxHp_(maxHp), hp_(maxHp), gemReward_(gemReward), scoreReward_(scoreReward) {
    size_ = { 96.f, 96.f };
    pointLow_ = scoreReward;
    pointHigh_ = scoreReward;
}

Boss::~Boss() {
    delete phase_;
}

void Boss::aiUpdate(float dt, World& world) {
    if (phase_) phase_->update(*this, dt, world);
}

void Boss::damage(int amount, World& world) {
    if (hp_ <= 0) return;
    hp_ -= amount;
    if (hp_ <= 0) {
        hp_ = 0;
        onDefeated(world);
    }
}

void Boss::setPhase(BossPhase* next, World& world) {
    if (phase_) phase_->onExit(*this);
    delete phase_;
    phase_ = next;
    if (phase_) phase_->onEnter(*this);
    (void)world;
}

void Boss::onDefeated(World& world) {
    for (std::size_t i = 0; i < world.playerCount(); ++i) {
        Player* p = world.player(i);
        if (p->stats().lives > 0) {
            p->stats().score += scoreReward_;
            p->stats().gems  += gemReward_;
        }
    }
    alive_ = false;
}
