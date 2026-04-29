#include "SnowballStates.h"

#include "Snowball.h"
#include "../enemies/Enemy.h"
#include "../enemies/bosses/Boss.h"
#include "../Player.h"
#include "../Platform.h"
#include "../../core/Constants.h"
#include "../../levels/World.h"

// ----- FlyingState -----
void FlyingState::onEnter(Snowball& sb) { traveled_ = 0.f; sb.setRadius(constants::SNOWBALL_W * 0.5f); }

void FlyingState::update(Snowball& sb, float dt, World& world) {
    float dx = sb.velocity().x * dt;
    Vec2 p = sb.position() + Vec2{ dx, 0.f };

    // Screen wrap (snowball only — players are bounded).
    if (p.x + sb.hitbox().w < 0.f) p.x = constants::PLAY_W;
    else if (p.x > constants::PLAY_W) p.x = -sb.hitbox().w;

    sb.setPosition(p);
    traveled_ += std::abs(dx);
    if (traveled_ >= sb.distanceBudget()) {
        sb.kill(); return;
    }

    // Hit any enemy.
    HitBox box = sb.hitbox();
    for (std::size_t i = 0; i < world.enemyCount(); ++i) {
        Enemy* e = world.enemyAt(i);
        if (!e->alive() || e->isEncased()) continue;
        if (!box.intersects(e->hitbox())) continue;

        // Bosses take 1 HP; other enemies progress encase.
        if (auto* b = dynamic_cast<Boss*>(e)) {
            b->damage(1, world);
            sb.kill();
            return;
        }
        bool fully = e->onSnowballHit(world);
        if (fully) {
            sb.attachTo(e);
            sb.setState(new EncasedRestingState(), world);
        } else {
            sb.kill();
        }
        return;
    }
}

// ----- EncasingState -----
void EncasingState::onEnter(Snowball&) { timer_ = constants::SNOWBALL_ENCASE_TIME; }
void EncasingState::update(Snowball& sb, float dt, World& world) {
    timer_ -= dt;
    if (timer_ <= 0.f) sb.setState(new EncasedRestingState(), world);
}

// ----- EncasedRestingState -----
void EncasedRestingState::onEnter(Snowball& sb) {
    sb.setRadius(constants::SNOWBALL_W * 0.6f);
    freeTimer_ = constants::SNOWBALL_BREAK_FREE_DELAY;
    sb.setVelocity({ 0.f, 0.f });
}

void EncasedRestingState::update(Snowball& sb, float dt, World& world) {
    // Track attached enemy's position.
    if (Enemy* e = sb.attachedEnemy()) {
        if (!e->alive()) { sb.kill(); return; }
        sb.setPosition({ e->position().x - 4.f, e->position().y - 4.f });
    } else {
        // Attached enemy reference lost; treat as a static blob at current pos.
        Vec2 v = sb.velocity();
        v.y += constants::GRAVITY * dt;
        sb.setVelocity(v);
        Vec2 p = sb.position() + v * dt;
        sb.setPosition(p);
        for (std::size_t i = 0; i < world.platformCount(); ++i) {
            HitBox pb = world.platform(i)->hitbox();
            HitBox sbb = sb.hitbox();
            if (sbb.intersects(pb) && sbb.centre().y < pb.centre().y) {
                sb.setPosition({ p.x, pb.y - sbb.h });
                sb.setVelocity({ 0.f, 0.f });
                break;
            }
        }
    }

    // Player can kick.
    HitBox sbb = sb.hitbox();
    for (std::size_t i = 0; i < world.playerCount(); ++i) {
        Player* p = world.player(i);
        if (!p->alive()) continue;
        if (!sbb.intersects(p->hitbox())) continue;
        bool toRight = p->position().x < sbb.x;
        sb.setOwner(p);
        sb.kick(toRight);
        sb.setState(new RollingState(), world);
        return;
    }

    freeTimer_ -= dt;
    if (freeTimer_ <= 0.f) sb.setState(new BreakingFreeState(), world);
}

// ----- RollingState -----
void RollingState::onEnter(Snowball& sb) {
    if (Enemy* e = sb.attachedEnemy()) {
        // The encased enemy itself is consumed when the ball starts rolling —
        // it becomes part of the snowball.
        e->kill();
        sb.attachTo(nullptr);
    }
    sb.setRadius(constants::SNOWBALL_W * 0.7f);
}

void RollingState::update(Snowball& sb, float dt, World& world) {
    // Friction on x; gravity on y.
    Vec2 v = sb.velocity();
    if (v.x > 0.f)      { v.x -= constants::SNOWBALL_ROLL_DECEL * dt; if (v.x < 0.f) v.x = 0.f; }
    else if (v.x < 0.f) { v.x += constants::SNOWBALL_ROLL_DECEL * dt; if (v.x > 0.f) v.x = 0.f; }
    v.y += constants::GRAVITY * dt;
    sb.setVelocity(v);

    Vec2 p = sb.position() + v * dt;
    sb.setPosition(p);

    // Wrap horizontally; die after one wrap.
    if (p.x + sb.hitbox().w < 0.f)  { sb.kill(); return; }
    if (p.x > constants::PLAY_W)    { sb.kill(); return; }

    // Resolve against platforms.
    HitBox box = sb.hitbox();
    for (std::size_t i = 0; i < world.platformCount(); ++i) {
        HitBox pb = world.platform(i)->hitbox();
        if (!box.intersects(pb)) continue;
        // Resolve along smallest penetration axis.
        float overlapX = std::min(box.right(), pb.right()) - std::max(box.x, pb.x);
        float overlapY = std::min(box.bottom(), pb.bottom()) - std::max(box.y, pb.y);
        if (overlapY < overlapX) {
            if (box.centre().y < pb.centre().y) {
                sb.setPosition({ p.x, pb.y - box.h });
                v.y = 0.f;
            } else {
                sb.setPosition({ p.x, pb.bottom() });
                v.y = 0.f;
            }
        } else {
            sb.kill(); return;          // hit a wall — die
        }
        sb.setVelocity(v);
        box = sb.hitbox();
    }

    // Kill enemies on contact.
    for (std::size_t i = 0; i < world.enemyCount(); ++i) {
        Enemy* e = world.enemyAt(i);
        if (!e->alive()) continue;
        if (!box.intersects(e->hitbox())) continue;
        if (auto* b = dynamic_cast<Boss*>(e)) {
            b->damage(1, world);
        } else {
            int chain = sb.chainCount();
            int base  = e->pointValueRandom();
            int award = base + base * chain * constants::CHAIN_BONUS_PCT / 100;
            if (sb.owner()) sb.owner()->stats().score += award;
            sb.addChain();
            world.requestPickupOnEnemyDeath(e);
            e->kill();
        }
    }

    if (std::abs(v.x) < 1.f && v.y == 0.f) {
        // Stopped — return to resting (becomes a re-encased blob).
        sb.setState(new EncasedRestingState(), world);
    }
}

// ----- BreakingFreeState -----
void BreakingFreeState::onEnter(Snowball& sb) {
    if (Enemy* e = sb.attachedEnemy()) {
        // Force the enemy to break free instantly. Setting encased_ to false
        // is done internally by Enemy::update once encaseFreeTimer hits 0;
        // we just mark the snowball dead so the enemy resumes its own AI.
        (void)e;
    }
    sb.kill();
}

void BreakingFreeState::update(Snowball& sb, float, World&) {
    sb.kill();
}
