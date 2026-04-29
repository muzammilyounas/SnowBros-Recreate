#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include "../util/OwningArray.h"

class Entity;
class Platform;
class Player;
class Enemy;
class Boss;
class Snowball;
class Projectile;
class Pickup;
class InputManager;
class GameApp;

// World — the live, mutable, per-level container that aggregates every
// entity in the active game session. PlayState owns one World and forwards
// update/draw to it each frame.
class World {
public:
    explicit World(GameApp& app);
    ~World();

    World(const World&)            = delete;
    World& operator=(const World&) = delete;

    void update(float dt);
    void draw(sf::RenderWindow& window) const;

    // Adds — World takes ownership.
    void addPlatform (Platform*  p);
    void addPlayer   (Player*    p);
    void addEnemy    (Enemy*     e);
    void addPickup   (Pickup*    p);
    void setBoss     (Boss*      b);

    // Spawns are queued and flushed at the end of update so iteration is safe.
    void spawnEnemy     (Enemy*      e);
    void spawnProjectile(Projectile* p);
    void spawnSnowball  (Snowball*   s);
    void spawnPickup    (Pickup*     p);

    // Per-axis sweep that moves `e` by its current velocity * dt and resolves
    // overlaps against every platform.
    void moveAndCollide(Entity& e, float dt);

    // Notifications from gameplay subsystems.
    void requestPickupOnEnemyDeath(Enemy* e);
    void requestStarPicker(Player* p);

    bool starPickerRequested() const { return starPickerPlayer_ != nullptr; }
    Player* consumeStarPickerRequest();

    // Accessors used by AI / projectiles.
    InputManager& input();
    GameApp&      app() { return app_; }

    std::size_t platformCount() const { return platforms_.size(); }
    std::size_t playerCount()   const { return players_.size(); }
    std::size_t enemyCount()    const { return enemies_.size(); }
    std::size_t projectileCount() const { return projectiles_.size(); }
    std::size_t snowballCount() const { return snowballs_.size(); }
    std::size_t pickupCount()   const { return pickups_.size(); }

    Player*     player    (std::size_t i) { return players_[i]; }
    Platform*   platform  (std::size_t i) { return platforms_[i]; }
    Enemy*      enemyAt   (std::size_t i) { return enemies_[i]; }
    Pickup*     pickupAt  (std::size_t i) { return pickups_[i]; }

    Boss*       boss() const { return boss_; }

    // True when no enemies remain alive (including boss).
    bool        levelCleared() const;

    // Non-boss enemy count for HUD / progress.
    std::size_t standardEnemiesRemaining() const;

private:
    void flushSpawns();
    void purgeDead();

    GameApp&  app_;
    OwningArray<Platform>   platforms_;
    OwningArray<Player>     players_;
    OwningArray<Enemy>      enemies_;
    OwningArray<Projectile> projectiles_;
    OwningArray<Snowball>   snowballs_;
    OwningArray<Pickup>     pickups_;

    // Pending spawn queues — appended during update, flushed at end.
    OwningArray<Enemy>      pendingEnemies_;
    OwningArray<Projectile> pendingProjectiles_;
    OwningArray<Snowball>   pendingSnowballs_;
    OwningArray<Pickup>     pendingPickups_;

    Boss*   boss_              = nullptr;     // weak alias into enemies_
    Player* starPickerPlayer_  = nullptr;
};
