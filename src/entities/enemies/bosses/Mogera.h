// #pragma once

// #include "Boss.h"
// #include <SFML/Graphics/Text.hpp>

// enum class EggState { FALLING, CRACKING, HATCHED };

// struct MogeraEgg {
//     float x = 0.f;
//     float y = 0.f;
//     float velocityY = 0.f;
//     float crackTimer = 0.f;
//     bool  active = false;
//     int   frameIndex = 0;
//     float animTimer = 0.f;
//     EggState state = EggState::FALLING;
// };

// /**
//  * Mogera - Level 5 boss. Stationary boss that drops eggs which hatch into MogeraChild.
//  */
// class Mogera : public Boss {
// public:
//     /**
//      * Construct Mogera with health, gem reward, and score reward.
//      */
//     Mogera();

//     void update(float dt, World& world) override;
//     void draw(sf::RenderWindow& window,
//               bool debugHitboxes,
//               bool debugFull) const override;

//     const char* typeName() const override { return "Mogera"; }
//     const char* sheetName() const override { return "Mogera.png"; }
//     std::size_t idleFrameIndex()    const override { return 0; }
//     std::size_t walkStartIndex()    const override { return 0; }
//     std::size_t walkFrameCount()    const override { return 4; }
//     std::size_t encasedFrameIndex() const override { return 0; }

// private:
//     void updateSway(float dt);
//     void updateEggs(float dt, World& world);
//     void spawnEgg();
//     void drawHealthBar(sf::RenderWindow& window) const;

//     static const int MAX_EGGS = 8;
//     MogeraEgg eggs_[MAX_EGGS];
//     int eggCount_ = 0;
//     int activeChildCount_ = 0;

//     float swayTimer_ = 0.f;
//     bool  swayRight_ = true;
//     float spawnTimer_ = 0.f;
//     float originX_ = 700.f;
//     bool  initialized_ = false;
//     mutable sf::Text healthLabel_;
//     mutable bool healthLabelReady_ = false;
// };


#pragma once
#include <SFML/Graphics.hpp>
#include "Enemy.h"
#include "MogeraChild.h"

/**
 * Mogera - Mid-game boss encountered at Level 5.
 * Spawns on the rightmost platform. Stationary with a gentle idle sway.
 * Primary attack: drops MogeraEggs that hatch into MogeraChild enemies.
 * Requires 20 snowball hits to defeat. Cannot be encased.
 * On defeat: awards 5000 pts and 200 gems per player.
 */
class Mogera : public Enemy
{
public:
    // ── Public egg state enum (needed by Mogera internally) ─────────────
    enum class EggState { FALLING, CRACKING, HATCHED };

    /**
     * Egg struct - a falling/cracking object dropped by Mogera.
     * Lives in a fixed-size array inside Mogera. Not heap-allocated.
     */
    struct MogeraEgg
    {
        float     x;            ///< Left edge X
        float     y;            ///< Top edge Y
        float     velocityX;    ///< Horizontal rolling velocity (px/sec)
        float     crackTimer;   ///< Time spent in CRACKING state
        float     animTimer;    ///< Frame animation accumulator
        int       frameIndex;   ///< Current crack animation frame (0-2)
        bool      active;       ///< Is this slot in use?
        EggState  state;        ///< Current state
    };

    // ── Array limits ──────────────────────────────────────────────────────
    static const int MAX_EGGS     = 8;   ///< Max simultaneous eggs in flight
    static const int MAX_CHILDREN = 8;   ///< Max simultaneous MogeraChildren alive

    /**
     * Constructor.
     * @param spawnX  X position of spawn (rightmost platform centre)
     * @param spawnY  Y position of spawn (platform top)
     */
    Mogera(float spawnX, float spawnY);

    /** Destructor - frees heap-allocated MogeraChild objects */
    virtual ~Mogera();

    /**
     * Update Mogera each frame: sway, spawn eggs, update eggs,
     * update children, phase transitions.
     * @param dt Delta time in seconds.
     */
    virtual void update(float dt) override;

    /**
     * Draw Mogera, all active eggs, all active children,
     * the health bar, and (if debug) hitboxes.
     * @param window  SFML render window.
     * @param debug   Draw hitbox outlines when true.
     */
    virtual void draw(sf::RenderWindow& window, bool debug) override;

    /** Returns Mogera's main body hitbox (inset from sprite). */
    virtual sf::FloatRect getHitBox() const override;

    /** Returns true while Mogera is alive (not finished dying). */
    virtual bool isAlive() const override;

    /**
     * Apply a snowball hit. Each hit reduces HP by 1.
     * Triggers phase change at HP == 10.
     * @param amount Damage amount (normally 1).
     */
    virtual void takeDamage(int amount) override;

    /** Returns 200 gems (boss reward, split to players by game manager). */
    virtual int getGemDrop() const override;

    /** Returns fixed 5000 score on defeat. */
    virtual int getScoreDrop() const override;

    /** Mogera cannot be encased - always returns false. */
    virtual bool isEncaseable() const override;

    /**
     * Set platform data so eggs know where to land and children can walk.
     * @param ys     Array of platform top-Y values
     * @param xs     Array of platform left-X values
     * @param widths Array of platform widths
     * @param count  Number of platforms
     */
    void setPlatforms(float* ys, float* xs, float* widths, int count);

    /**
     * Must be called each frame by the game manager to report how many
     * MogeraChildren are currently alive (so Mogera can cap spawning).
     * Alternatively call decrementChildCount() when a child dies.
     */
    void decrementChildCount();

    /** Provide textures - Mogera does not own these. */
    void setIdleTexture(sf::Texture& tex);
    void setAngryTexture(sf::Texture& tex);
    void setEggTexture(sf::Texture& tex);
    void setEggCrackTexture(sf::Texture& tex);  ///< 3-frame horizontal strip
    void setDeathTexture(sf::Texture& tex);     ///< 6-frame horizontal strip

    /** Provide textures forwarded to MogeraChild instances. */
    void setChildWalkTexture(sf::Texture& tex);
    void setChildEncasedTexture(sf::Texture& tex);

    /** Returns pointer to the i-th child (0-based). Returns nullptr if invalid. */
    MogeraChild* getChild(int index);

    /** Returns how many child slots are currently in use (alive or dead). */
    int getChildCount() const;

    /** Returns true if Mogera's death animation has fully completed. */
    bool isDeathComplete() const;

    /** Returns current X position */
    float getX() const;

    /** Returns current Y position */
    float getY() const;

private:
    // ── Position ─────────────────────────────────────────────────────────
    float mX;           ///< Current X (top-left of sprite)
    float mY;           ///< Current Y (top-left of sprite)
    float mOriginX;     ///< Spawn X (used as sway centre)

    // ── Health & Phase ────────────────────────────────────────────────────
    int   mCurrentHP;
    static const int MAX_HP     = 20;
    int   mPhase;               ///< 1 = normal, 2 = enraged (HP <= 10)
    bool  mAlive;
    bool  mDying;               ///< True when death animation is playing
    float mDeathAnimTimer;
    int   mDeathFrameIndex;
    bool  mDeathComplete;

    // ── Vertical Movement ────────────────────────────────────────────────────
    float mSwayTimer;           ///< Time in current sway direction
    bool  mSwayDown;            ///< Current sway direction (true = down)
    static constexpr float SWAY_SPEED    = 20.0f;  ///< px/sec
    static constexpr float SWAY_INTERVAL = 1.5f;   ///< Seconds per direction
    static constexpr float SWAY_RANGE    = 40.0f;  ///< Max px from origin (vertical range)

    // ── Animation ─────────────────────────────────────────────────────────
    float mAnimTimer;
    int   mFrameIndex;
    static const int IDLE_FRAMES  = 4;
    static const int ANGRY_FRAMES = 2;
    static const int DEATH_FRAMES = 6;
    static constexpr float IDLE_FRAME_DUR  = 0.30f;
    static constexpr float ANGRY_FRAME_DUR = 0.15f;
    static constexpr float DEATH_FRAME_DUR = 0.25f; // 6 frames * 0.25 = 1.5 sec total

    // ── Egg Spawn ─────────────────────────────────────────────────────────
    float mEggSpawnTimer;         ///< Counts up toward spawn interval
    float mEggSpawnInterval;      ///< Phase 1: 3.0s, Phase 2: 1.5s
    MogeraEgg mEggs[MAX_EGGS];
    int   mEggCount;              ///< Number of currently active eggs

    static constexpr float EGG_CRACK_DURATION = 0.40f;  ///< Seconds to hatch
    static constexpr float EGG_FRAME_DUR      = 0.13f;  ///< Per crack frame
    static const int EGG_CRACK_FRAMES         = 3;

    // ── Children ─────────────────────────────────────────────────────────
    MogeraChild* mChildren[MAX_CHILDREN];  ///< Heap-allocated children
    int          mChildCount;              ///< Total slots used (alive + newly dead)
    int          mActiveChildCount;        ///< Currently alive children

    // ── Platform Data ─────────────────────────────────────────────────────
    static const int MAX_PLATFORMS = 16;
    float mPlatformTopY[MAX_PLATFORMS];
    float mPlatformLeftX[MAX_PLATFORMS];
    float mPlatformWidth[MAX_PLATFORMS];
    int   mPlatformCount;

    // ── Textures (not owned) ──────────────────────────────────────────────
    sf::Texture* mTexIdle;
    sf::Texture* mTexAngry;
    sf::Texture* mTexEgg;
    sf::Texture* mTexEggCrack;
    sf::Texture* mTexDeath;
    sf::Texture* mTexChildWalk;
    sf::Texture* mTexChildEncased;

    // ── Sprites ───────────────────────────────────────────────────────────
    sf::Sprite mSprite;
    sf::Sprite mEggSprite;
    sf::RectangleShape mDebugRect;

    // ── Health Bar shapes ─────────────────────────────────────────────────
    sf::RectangleShape mHPBarBackground;
    sf::RectangleShape mHPBarFill;
    sf::Font           mFont;          ///< For "MOGERA" label
    sf::Text           mHPLabel;
    bool               mFontLoaded;

    // ── Size constants ────────────────────────────────────────────────────
    static constexpr float SPRITE_W = 80.0f;
    static constexpr float SPRITE_H = 100.0f;
    static constexpr float EGG_W    = 20.0f;
    static constexpr float EGG_H    = 20.0f;
    static constexpr float GRAVITY  = 980.0f;
    static constexpr float SCREEN_W = 800.0f;

    // ── Private helpers ───────────────────────────────────────────────────
    /** Update idle sway movement */
    void updateSway(float dt);

    /** Tick egg spawn timer and emit a new egg if ready */
    void updateEggSpawn(float dt);

    /** Update all active eggs (fall, crack, hatch) */
    void updateEggs(float dt);

    /** Attempt to spawn a MogeraChild at egg position */
    void spawnChildAt(float x, float y);

    /** Update all alive MogeraChildren */
    void updateChildren(float dt);

    /** Draw all active eggs */
    void drawEggs(sf::RenderWindow& window, bool debug);

    /** Draw all active children */
    void drawChildren(sf::RenderWindow& window, bool debug);

    /** Draw the HP health bar at top-center of screen */
    void drawHealthBar(sf::RenderWindow& window);

    /** Draw death animation and set mDeathComplete when done */
    void updateDeathAnim(float dt);

    /** Check whether to transition from phase 1 to phase 2 */
    void checkPhaseTransition();

    /** Find the platform Y that an egg should land on given egg X */
    float findLandingY(float eggX, float eggCurrentY);
};