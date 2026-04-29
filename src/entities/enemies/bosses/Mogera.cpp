#include "Mogera.h"

#include "MogeraChild.h"
#include "../../../core/Constants.h"
#include "../../../levels/World.h"
#include "../../../util/Rng.h"

namespace {

class MogeraSpawnPhase;

class MogeraIdlePhase : public BossPhase {
public:
    explicit MogeraIdlePhase(float duration) : duration_(duration) {}
    void onEnter(Boss&) override { timer_ = duration_; }
    void update(Boss& boss, float dt, World& world) override;
    const char* name() const override { return "Mogera.Idle"; }
private:
    float duration_;
    float timer_ = 0.f;
};

class MogeraSpawnPhase : public BossPhase {
public:
    void onEnter(Boss&) override { timer_ = 0.4f; }
    void update(Boss& boss, float dt, World& world) override;
    const char* name() const override { return "Mogera.Spawn"; }
private:
    float timer_ = 0.f;
};

void MogeraIdlePhase::update(Boss& boss, float dt, World& world) {
    timer_ -= dt;
    if (timer_ <= 0.f) {
        boss.setPhase(new MogeraSpawnPhase(), world);
    }
}

void MogeraSpawnPhase::update(Boss& boss, float dt, World& world) {
    timer_ -= dt;
    if (timer_ <= 0.f) {
        float vx = (Rng::chancePercent(50) ? -1.f : 1.f) * 120.f;
        Vec2 spawnAt = boss.position()
                     + Vec2{ boss.hitbox().w * 0.5f, boss.hitbox().h - 24.f };
        auto* child = new MogeraChild(ColorVariant::Red, vx);
        child->setPosition(spawnAt);
        world.spawnEnemy(child);
        float idleDur = (boss.hp() < boss.maxHp() / 2) ? 0.8f : 1.6f;
        boss.setPhase(new MogeraIdlePhase(idleDur), world);
    }
}

} // namespace

Mogera::Mogera()
    : Boss(/*maxHp=*/16,
           /*gemReward=*/constants::MOGERA_GEM_REWARD,
           /*scoreReward=*/constants::MOGERA_SCORE_REWARD) {
    size_ = { 96.f, 96.f };
    phase_ = new MogeraIdlePhase(1.6f);
}
