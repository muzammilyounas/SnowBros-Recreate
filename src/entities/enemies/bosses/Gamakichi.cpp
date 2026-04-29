#include "Gamakichi.h"

#include "MogeraChild.h"
#include "../../../core/Constants.h"
#include "../../../levels/World.h"
#include "../../Player.h"
#include "../../projectiles/Rocket.h"
#include "../../../util/Rng.h"

namespace {

class GamakichiPhase1 : public BossPhase {
public:
    void onEnter(Boss&) override { cooldown_ = 1.0f; }
    void update(Boss& boss, float dt, World& world) override;
    const char* name() const override { return "Gamakichi.P1"; }
private:
    float cooldown_ = 1.f;
};

class GamakichiPhase2 : public BossPhase {
public:
    void onEnter(Boss&) override { cooldown_ = 0.8f; armToggle_ = false; }
    void update(Boss& boss, float dt, World& world) override;
    const char* name() const override { return "Gamakichi.P2"; }
private:
    float cooldown_ = 0.8f;
    bool  armToggle_ = false;
};

class GamakichiPhase3 : public BossPhase {
public:
    void onEnter(Boss&) override { cooldown_ = 0.5f; }
    void update(Boss& boss, float dt, World& world) override;
    const char* name() const override { return "Gamakichi.P3"; }
private:
    float cooldown_ = 0.5f;
};

void GamakichiPhase1::update(Boss& boss, float dt, World& world) {
    cooldown_ -= dt;
    if (cooldown_ <= 0.f) {
        cooldown_ = 2.0f;
        if (world.playerCount() > 0) {
            Vec2 pos = boss.position() + Vec2{ 16.f, boss.hitbox().h * 0.5f };
            Vec2 dir = (world.player(0)->position() - pos).normalized();
            world.spawnProjectile(new Rocket(pos, dir, 220.f));
        }
    }
}

void GamakichiPhase2::update(Boss& boss, float dt, World& world) {
    cooldown_ -= dt;
    if (cooldown_ <= 0.f) {
        cooldown_ = 1.2f;
        if (world.playerCount() > 0) {
            Vec2 pos = boss.position() + Vec2{ armToggle_ ? 12.f : boss.hitbox().w - 12.f, boss.hitbox().h * 0.5f };
            Vec2 dir = (world.player(0)->position() - pos).normalized();
            world.spawnProjectile(new Rocket(pos, dir, 240.f));
            armToggle_ = !armToggle_;
        }
    }
}

void GamakichiPhase3::update(Boss& boss, float dt, World& world) {
    cooldown_ -= dt;
    if (cooldown_ <= 0.f) {
        cooldown_ = 0.8f;
        if (world.playerCount() > 0) {
            Vec2 origin = boss.position() + Vec2{ boss.hitbox().w * 0.5f, boss.hitbox().h * 0.5f };
            for (int s = -1; s <= 1; ++s) {
                Vec2 pos = origin + Vec2{ s * 24.f, 0.f };
                Vec2 dir = (world.player(0)->position() - pos).normalized();
                world.spawnProjectile(new Rocket(pos, dir, 260.f));
            }
            float vx = (Rng::chancePercent(50) ? -1.f : 1.f) * 140.f;
            auto* mc = new MogeraChild(ColorVariant::Red, vx);
            mc->setPosition({ origin.x, origin.y + 20.f });
            world.spawnEnemy(mc);
        }
    }
}

} // namespace

Gamakichi::Gamakichi()
    : Boss(/*maxHp=*/24, /*gemReward=*/constants::GAMAKICHI_GEM_REWARD,
           /*scoreReward=*/constants::GAMAKICHI_SCORE_REWARD) {
    size_ = { 140.f, 110.f };
    phase_ = new GamakichiPhase1();
}

void Gamakichi::aiUpdate(float dt, World& world) {
    Boss::aiUpdate(dt, world);
    int third = maxHp_ / 3;
    if (hp_ < 2 * third && hp_ >= third && (!phase_ || std::string(phase_->name()) != "Gamakichi.P2")) {
        setPhase(new GamakichiPhase2(), world);
    } else if (hp_ < third && (!phase_ || std::string(phase_->name()) != "Gamakichi.P3")) {
        setPhase(new GamakichiPhase3(), world);
    }
}
