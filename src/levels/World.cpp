#include "World.h"

#include <SFML/Graphics/RenderWindow.hpp>
#include "../core/GameApp.h"
#include "../core/Constants.h"
#include "../entities/Entity.h"
#include "../entities/Platform.h"
#include "../entities/Player.h"
#include "../entities/enemies/Enemy.h"
#include "../entities/enemies/bosses/Boss.h"
#include "../entities/snowball/Snowball.h"
#include "../entities/projectiles/Projectile.h"
#include "../entities/pickups/Pickup.h"
#include "../entities/pickups/Pickups.h"
#include "../util/Rng.h"

World::World(GameApp& app) : app_(app) {}
World::~World() = default;

void World::addPlatform(Platform* p) { platforms_.add(p); }
void World::addPlayer  (Player*  p)  { players_.add(p); }
void World::addEnemy   (Enemy*   e)  { enemies_.add(e); }
void World::addPickup  (Pickup*  p)  { pickups_.add(p); }

void World::setBoss(Boss* b) {
    boss_ = b;
    enemies_.add(b);
}

void World::spawnEnemy     (Enemy*      e) { pendingEnemies_.add(e); }
void World::spawnProjectile(Projectile* p) { pendingProjectiles_.add(p); }
void World::spawnSnowball  (Snowball*   s) { pendingSnowballs_.add(s); }
void World::spawnPickup    (Pickup*     p) { pendingPickups_.add(p); }

InputManager& World::input() { return app_.input(); }

void World::flushSpawns() {
    while (pendingEnemies_.size() > 0) {
        Enemy* e = pendingEnemies_.release(0);
        enemies_.add(e);
    }
    while (pendingProjectiles_.size() > 0) {
        Projectile* p = pendingProjectiles_.release(0);
        projectiles_.add(p);
    }
    while (pendingSnowballs_.size() > 0) {
        Snowball* s = pendingSnowballs_.release(0);
        snowballs_.add(s);
    }
    while (pendingPickups_.size() > 0) {
        Pickup* p = pendingPickups_.release(0);
        pickups_.add(p);
    }
}

void World::purgeDead() {
    enemies_.destroyIf([](const Enemy& e) { return !e.alive(); });
    projectiles_.destroyIf([](const Projectile& p) { return !p.alive(); });
    snowballs_.destroyIf([](const Snowball& s) { return !s.alive(); });
    pickups_.destroyIf([](const Pickup& p) { return !p.alive(); });
    if (boss_ && !boss_->alive()) boss_ = nullptr;
}

void World::update(float dt) {
    // Players first.
    for (std::size_t i = 0; i < players_.size(); ++i) {
        if (players_[i]->alive()) players_[i]->update(dt, *this);
    }
    // Enemies.
    {
        std::size_t n = enemies_.size();
        for (std::size_t i = 0; i < n; ++i) {
            if (enemies_[i]->alive()) enemies_[i]->update(dt, *this);
        }
    }
    // Projectiles + collide with players.
    {
        std::size_t n = projectiles_.size();
        for (std::size_t i = 0; i < n; ++i) {
            Projectile* pr = projectiles_[i];
            if (!pr->alive()) continue;
            pr->update(dt, *this);
            if (!pr->alive()) continue;
            HitBox pb = pr->hitbox();
            for (std::size_t j = 0; j < players_.size(); ++j) {
                Player* pl = players_[j];
                if (!pl->alive() || pl->isInvulnerable()) continue;
                if (pb.intersects(pl->hitbox())) {
                    pl->takeDamage();
                    pr->kill();
                    break;
                }
            }
        }
    }
    // Snowballs.
    {
        std::size_t n = snowballs_.size();
        for (std::size_t i = 0; i < n; ++i) {
            if (snowballs_[i]->alive()) snowballs_[i]->update(dt, *this);
        }
    }
    // Pickups.
    {
        std::size_t n = pickups_.size();
        for (std::size_t i = 0; i < n; ++i) {
            if (pickups_[i]->alive()) pickups_[i]->update(dt, *this);
        }
    }
    // Player ↔ enemy contact (un-encased): -1 life.
    for (std::size_t pi = 0; pi < players_.size(); ++pi) {
        Player* pl = players_[pi];
        if (!pl->alive() || pl->isInvulnerable()) continue;
        if (pl->powerups().isBalloonActive()) continue;     // immune to ground enemies
        for (std::size_t ei = 0; ei < enemies_.size(); ++ei) {
            Enemy* en = enemies_[ei];
            if (!en->alive() || en->isEncased() || en->isStunned()) continue;
            if (en->hitbox().intersects(pl->hitbox())) {
                pl->takeDamage();
                break;
            }
        }
    }

    flushSpawns();
    purgeDead();
}

void World::draw(sf::RenderWindow& window) const {
    bool dh = app_.debugHitboxes();
    bool df = app_.debugFull();
    for (std::size_t i = 0; i < platforms_.size();   ++i) platforms_[i]->draw(window, dh, df);
    for (std::size_t i = 0; i < pickups_.size();     ++i) pickups_[i]->draw(window, dh, df);
    for (std::size_t i = 0; i < enemies_.size();     ++i) enemies_[i]->draw(window, dh, df);
    for (std::size_t i = 0; i < snowballs_.size();   ++i) snowballs_[i]->draw(window, dh, df);
    for (std::size_t i = 0; i < projectiles_.size(); ++i) projectiles_[i]->draw(window, dh, df);
    for (std::size_t i = 0; i < players_.size();     ++i) players_[i]->draw(window, dh, df);
}

void World::moveAndCollide(Entity& e, float dt) {
    Vec2 pos = e.position();
    Vec2 vel = e.velocity();

    pos.x += vel.x * dt;
    e.setPosition(pos);
    HitBox b = e.hitbox();
    for (std::size_t i = 0; i < platforms_.size(); ++i) {
        HitBox pb = platforms_[i]->hitbox();
        if (!b.intersects(pb)) continue;
        if (b.centre().x < pb.centre().x) pos.x = pb.x - b.w;
        else                              pos.x = pb.right();
        vel.x = 0.f;
        e.setPosition(pos);
        b = e.hitbox();
    }

    bool onGround = false;
    pos.y += vel.y * dt;
    e.setPosition(pos);
    b = e.hitbox();
    for (std::size_t i = 0; i < platforms_.size(); ++i) {
        HitBox pb = platforms_[i]->hitbox();
        if (!b.intersects(pb)) continue;
        if (b.centre().y < pb.centre().y) {
            pos.y = pb.y - b.h;
            onGround = true;
        } else {
            pos.y = pb.bottom();
        }
        vel.y = 0.f;
        e.setPosition(pos);
        b = e.hitbox();
    }

    if (pos.x < 0.f)                     pos.x = 0.f;
    if (pos.x + b.w > constants::PLAY_W) pos.x = constants::PLAY_W - b.w;
    if (pos.y + b.h > constants::PLAY_H) {
        pos.y = constants::PLAY_H - b.h;
        vel.y = 0.f;
        onGround = true;
    }

    e.setPosition(pos);
    e.setVelocity(vel);

    if (auto* p = dynamic_cast<Player*>(&e)) {
        p->setOnGround(onGround);
    }
}

void World::requestPickupOnEnemyDeath(Enemy* e) {
    Vec2 at = e->position();
    if (Rng::chancePercent(constants::POWERUP_DROP_PCT)) {
        int kind = Rng::intRange(0, 3);
        Pickup* p = nullptr;
        switch (kind) {
            case 0: p = new SpeedBoost(at); break;
            case 1: p = new SnowballPowerUp(at); break;
            case 2: p = new DistanceUp(at); break;
            case 3: p = new BalloonMode(at); break;
        }
        if (p) spawnPickup(p);
        return;
    }
    if (Rng::chancePercent(constants::LIFE_DROP_PCT)) {
        spawnPickup(new ExtraLife(at));
        return;
    }
    if (Rng::chancePercent(constants::GEM_DROP_PCT)) {
        spawnPickup(new GemPickup(at));
    }
}

void World::requestStarPicker(Player* p) { starPickerPlayer_ = p; }
Player* World::consumeStarPickerRequest() {
    Player* p = starPickerPlayer_;
    starPickerPlayer_ = nullptr;
    return p;
}

bool World::levelCleared() const {
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        if (enemies_[i]->alive()) return false;
    }
    return true;
}

std::size_t World::standardEnemiesRemaining() const {
    std::size_t n = 0;
    for (std::size_t i = 0; i < enemies_.size(); ++i) {
        if (enemies_[i]->alive()) ++n;
    }
    return n;
}
