// #pragma once

// #include "Boss.h"
// #include <SFML/Graphics/Text.hpp>

// struct GamakichiRocket {
//     float x = 0.f;
//     float y = 0.f;
//     float velocityX = 0.f;
//     float velocityY = 0.f;
//     bool  active = false;
//     bool  exploding = false;
//     float explodeTimer = 0.f;
//     int   frameIndex = 0;
//     float animTimer = 0.f;
// };

// /**
//  * Gamakichi - Level 10 final boss with rockets and child spawns.
//  */
// class Gamakichi : public Boss {
// public:
//     /**
//      * Construct the final boss.
//      */
//     Gamakichi();

//     void update(float dt, World& world) override;
//     void draw(sf::RenderWindow& window,
//               bool debugHitboxes,
//               bool debugFull) const override;

//     const char* typeName() const override { return "Gamakichi"; }
//     const char* sheetName() const override { return "Gamakichi.png"; }
//     std::size_t idleFrameIndex()    const override { return 0; }
//     std::size_t walkStartIndex()    const override { return 0; }
//     std::size_t walkFrameCount()    const override { return 2; }
//     std::size_t encasedFrameIndex() const override { return 1; }

// private:
//     void updateEntry(float dt);
//     void updateMovement(float dt);
//     void updateRockets(float dt, World& world);
//     void fireVolley(World& world);
//     void spawnRocket(float startX, float startY, float vX, float vY);
//     void drawHealthBar(sf::RenderWindow& window) const;

//     bool isEntering_ = true;
//     float attackTimer_ = 0.f;
//     float driftDir_ = 1.f;
//     float childSpawnTimer_ = 0.f;
//     float lastExplosionFrameTimer_ = 0.f;

//     static const int MAX_ROCKETS = 32;
//     GamakichiRocket rockets_[MAX_ROCKETS];
//     int rocketCount_ = 0;
//     mutable sf::Text healthLabel_;
//     mutable bool healthLabelReady_ = false;
// };


#pragma once
#include <SFML/Graphics.hpp>
#include "Enemy.h"

/**
 * Gamakichi - Final boss of the game, encountered at Level 10.
 * A giant toad-like creature that enters from the bottom of the screen.
 * Fires artillery rockets from mechanical arms and spawns toad-children.
 * Has 3 attack phases, 50 HP total, and awards 10000 pts + 500 gems on defeat.
 * Cannot be encased. Slow horizontal drift during combat.
 */
class Gamakichi : public Enemy
{
public:
    // ── Phase enum ─────────────────────────────────────────────────────────
    enum class Phase { ENTERING, PHASE1, PHASE2, PHASE3, DYING };

    // ── Rocket state ────────────────────────────────────────────────────────
    /**
     * GamakichiRocket - A single artillery rocket fired by Gamakichi.
     * Travels along a trajectory affected by light gravity.
     * Explodes on hitting a platform or player.
     */
    struct GamakichiRocket
    {
        float x;             ///< Current X position (centre)
        float y;             ///< Current Y position (centre)
        float velocityX;     ///< Horizontal velocity (px/sec)
        float velocityY;     ///< Vertical velocity (px/sec)
        bool  active;        ///< Is this rocket slot in use?
        bool  exploding;     ///< True during explosion animation
        float explodeTimer;  ///< Time spent in explosion state
        int   frameIndex;    ///< Current animation frame
        float animTimer;     ///< Animation accumulator
    };

    /**
     * GamakichiChild - Small toad-like enemy spawned by Gamakichi.
     * Shares nearly identical logic to MogeraChild but with higher speed.
     * Defined as a lightweight internal struct updated and drawn by Gamakichi.
     * Full encasing/chain kill logic is handled via the same external system.
     */
    struct GamakichiChild
    {
        float x;
        float y;
        float velocityX;
        float velocityY;
        bool  active;
        bool  facingRight;
        bool  onGround;
        bool  encased;
        float encaseShakeTimer;
        float animTimer;
        int   frameIndex;
        int   health;           ///< 1 hit to encase
    };

    // ── Array capacities ────────────────────────────────────────────────────
    static const int MAX_ROCKETS  = 32;
    static const int MAX_CHILDREN = 12;

    /**
     * Constructor.
     * @param screenWidth   Width of the screen (used for centring).
     * @param screenHeight  Height of the screen (used for entry start Y).
     */
    Gamakichi(float screenWidth, float screenHeight);

    /** Destructor */
    virtual ~Gamakichi();

    /**
     * Update all Gamakichi logic: entry movement, phase transitions,
     * attack timers, rocket movement, child movement.
     * @param dt Delta time in seconds.
     */
    virtual void update(float dt) override;

    /**
     * Draw Gamakichi body, rockets (with explosions), children,
     * health bar, and optional debug hitboxes.
     * @param window  SFML render window.
     * @param debug   Draw hitbox outlines when true.
     */
    virtual void draw(sf::RenderWindow& window, bool debug) override;

    /** Returns the main body collision hitbox (inset from sprite). */
    virtual sf::FloatRect getHitBox() const override;

    /** Returns true while Gamakichi is alive (entry + combat + not fully dead). */
    virtual bool isAlive() const override;

    /**
     * Apply snowball damage. Each hit reduces HP by 1.
     * Cannot be encased.
     * @param amount Damage amount (normally 1).
     */
    virtual void takeDamage(int amount) override;

    /** Returns 500 gems (boss reward). */
    virtual int getGemDrop() const override;

    /** Returns fixed 10000 score on defeat. */
    virtual int getScoreDrop() const override;

    /** Gamakichi cannot be encased - always returns false. */
    virtual bool isEncaseable() const override;

    /**
     * Provide platform data so rockets know when to explode
     * and children can land correctly.
     */
    void setPlatforms(float* ys, float* xs, float* widths, int count);

    /**
     * Set the player's current position each frame so rockets can aim.
     * @param px  Player centre X
     * @param py  Player centre Y
     */
    void setPlayerPosition(float px, float py);

    /**
     * Check whether a given hitbox overlaps any active rocket explosion.
     * Called by the game manager to test player damage from blast radius.
     * @param rect  The rectangle to test (e.g. player hitbox).
     * @return true if rect overlaps any active explosion zone.
     */
    bool isInExplosionRadius(sf::FloatRect rect) const;

    /**
     * Check whether a given hitbox overlaps any active GamakichiChild.
     * Returns the index of the first overlapping child, or -1 if none.
     */
    int  checkChildCollision(sf::FloatRect rect);

    /**
     * Apply damage to a child by index (called when a snowball hits it).
     * 1 hit = fully encased for children.
     */
    void damageChild(int index);

    /** Returns true when the death animation has fully completed. */
    bool isDeathComplete() const;

    /** Returns current X position */
    float getX() const;

    /** Returns current Y position */
    float getY() const;

    /** Returns the current phase */
    Phase getPhase() const;

    // ── Texture setters (Gamakichi does NOT own these) ───────────────────
    void setIdleTexture(sf::Texture& tex);
    void setEnragedTexture(sf::Texture& tex);
    void setDeathTexture(sf::Texture& tex);
    void setRocketTexture(sf::Texture& tex);       ///< Single frame or strip
    void setExplosionTexture(sf::Texture& tex);    ///< 4-frame horizontal strip
    void setChildTexture(sf::Texture& tex);        ///< Walk strip for children
    void setChildEncasedTexture(sf::Texture& tex);

private:
    // ── Position & movement ───────────────────────────────────────────────
    float mX;              ///< Top-left X of sprite
    float mY;              ///< Top-left Y of sprite
    float mCombatY;        ///< Target Y position after entry (fixed for combat)
    float mDriftDirection; ///< +1.0 = right, -1.0 = left
    float mScreenWidth;
    float mScreenHeight;

    // ── Phase & state ─────────────────────────────────────────────────────
    Phase mPhase;
    bool  mAlive;
    bool  mDeathComplete;

    // ── Health ─────────────────────────────────────────────────────────────
    int   mCurrentHP;
    static const int MAX_HP = 50;

    // ── Entry ──────────────────────────────────────────────────────────────
    static constexpr float ENTRY_SPEED = 80.0f; ///< px/sec upward

    // ── Drift ─────────────────────────────────────────────────────────────
    static constexpr float DRIFT_SPEED_P1   = 25.0f;
    static constexpr float DRIFT_SPEED_P3   = 50.0f;
    static constexpr float DRIFT_LEFT_BOUND = 50.0f;

    // ── Attack timers ─────────────────────────────────────────────────────
    float mAttackTimer;         ///< Counts toward next rocket volley
    float mAttackInterval;      ///< Seconds between volleys (phase-dependent)
    float mChildSpawnTimer;     ///< Counts toward next child spawn
    float mChildSpawnInterval;  ///< Seconds between child spawns

    // ── Animation ─────────────────────────────────────────────────────────
    float mAnimTimer;
    int   mFrameIndex;
    float mDeathAnimTimer;
    int   mDeathFrameIndex;

    static constexpr float IDLE_FRAME_DUR     = 0.50f;
    static constexpr float ENRAGED_FRAME_DUR  = 0.20f;
    static constexpr float DEATH_FRAME_DUR    = 0.1875f; // 1.5s / 8 frames
    static const int IDLE_FRAMES              = 2;
    static const int ENRAGED_FRAMES           = 2;
    static const int DEATH_FRAMES             = 8;

    // ── Hurt flash ────────────────────────────────────────────────────────
    bool  mHurt;
    float mHurtTimer;
    static constexpr float HURT_DURATION = 0.20f;

    // ── Rockets ────────────────────────────────────────────────────────────
    GamakichiRocket mRockets[MAX_ROCKETS];
    int             mRocketCount;  ///< Number of currently active rockets

    static constexpr float ROCKET_SPEED         = 250.0f;
    static constexpr float ROCKET_SPEED_P3      = 300.0f;
    static constexpr float ROCKET_GRAVITY       = 200.0f; ///< Light arc gravity
    static constexpr float EXPLODE_DURATION     = 0.50f;
    static constexpr float EXPLOSION_RADIUS     = 30.0f;
    static constexpr float EXPLODE_FRAME_DUR    = 0.125f;
    static const int       EXPLODE_FRAMES       = 4;

    // ── Children ───────────────────────────────────────────────────────────
    GamakichiChild mChildren[MAX_CHILDREN];
    int            mActiveChildCount;

    static constexpr float CHILD_SPEED          = 110.0f;
    static constexpr float CHILD_GRAVITY        = 980.0f;
    static constexpr float CHILD_SHAKE_DURATION = 5.0f;
    static constexpr float CHILD_FRAME_DUR      = 0.15f;
    static const int       CHILD_WALK_FRAMES    = 4;
    static constexpr float CHILD_W              = 24.0f;
    static constexpr float CHILD_H              = 24.0f;

    // ── Platform data ──────────────────────────────────────────────────────
    static const int MAX_PLATFORMS = 16;
    float mPlatformTopY[MAX_PLATFORMS];
    float mPlatformLeftX[MAX_PLATFORMS];
    float mPlatformWidth[MAX_PLATFORMS];
    int   mPlatformCount;

    // ── Player position (for rocket aiming) ───────────────────────────────
    float mPlayerX;
    float mPlayerY;

    // ── Textures (not owned) ───────────────────────────────────────────────
    sf::Texture* mTexIdle;
    sf::Texture* mTexEnraged;
    sf::Texture* mTexDeath;
    sf::Texture* mTexRocket;
    sf::Texture* mTexExplosion;
    sf::Texture* mTexChild;
    sf::Texture* mTexChildEncased;

    // ── Sprites ────────────────────────────────────────────────────────────
    sf::Sprite         mSprite;
    sf::Sprite         mRocketSprite;
    sf::Sprite         mExplosionSprite;
    sf::Sprite         mChildSprite;
    sf::RectangleShape mDebugRect;

    // ── HP Bar ─────────────────────────────────────────────────────────────
    sf::RectangleShape mHPBarBackground;
    sf::RectangleShape mHPBarFill;
    sf::Font           mFont;
    sf::Text           mHPLabel;
    bool               mFontLoaded;

    // ── Size constants ─────────────────────────────────────────────────────
    static constexpr float SPRITE_W  = 160.0f;
    static constexpr float SPRITE_H  = 160.0f;
    static constexpr float ROCKET_W  = 12.0f;
    static constexpr float ROCKET_H  = 8.0f;
    static constexpr float GROUND_Y  = 560.0f;

    // ─────────────────────────────────────────────────────────────────────
    // Private helpers
    // ─────────────────────────────────────────────────────────────────────

    /** Move Gamakichi upward during entry; transition to PHASE1 when at combatY */
    void updateEntry(float dt);

    /** Horizontal drift logic */
    void updateDrift(float dt);

    /** Fire a rocket volley based on current phase */
    void fireVolley();

    /** Fire one rocket from given origin toward (targetX, targetY) at speed */
    void fireRocket(float originX, float originY,
                    float targetX, float targetY, float speed);

    /** Fire one rocket from origin at a fixed angle (degrees) and speed */
    void fireRocketAngle(float originX, float originY,
                         float angleDeg, float speed);

    /** Update all active rockets: movement, collision, explosion timing */
    void updateRockets(float dt);

    /** Spawn children based on current phase rules */
    void spawnChildren();

    /** Update all active children: movement, gravity, shake timer */
    void updateChildren(float dt);

    /** Apply gravity to a child and land it on the nearest platform */
    void applyChildGravity(GamakichiChild& child, float dt);

    /** Draw all active rockets and explosions */
    void drawRockets(sf::RenderWindow& window, bool debug);

    /** Draw all active children */
    void drawChildren(sf::RenderWindow& window, bool debug);

    /** Draw the HP bar at top-centre */
    void drawHealthBar(sf::RenderWindow& window);

    /** Update death animation; set mDeathComplete when finished */
    void updateDeathAnim(float dt);

    /** Evaluate phase transitions from HP thresholds */
    void checkPhaseTransition();

    /**
     * Check whether a rocket's current position overlaps a platform.
     * @return true if rocket should explode.
     */
    bool rocketHitsPlatform(const GamakichiRocket& r) const;

    /** Returns the right-edge drift bound based on sprite width */
    float driftRightBound() const;
};