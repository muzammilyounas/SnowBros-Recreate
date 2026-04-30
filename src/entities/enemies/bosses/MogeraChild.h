// #pragma once

// #include "../Enemy.h"
// #include <SFML/Graphics/RenderWindow.hpp>

// /**
//  * MogeraChild - Small minion spawned by Mogera.
//  * Moves horizontally across the screen and is affected by gravity.
//  * Encased by a single snowball hit and can be rolled to destroy other enemies.
//  */
// class MogeraChild : public Enemy {
// public:
//     /**
//      * Construct a MogeraChild with the given variant and initial horizontal speed.
//      */
//     MogeraChild(ColorVariant variant, float xVelocity);

//     /**
//      * Update the child each frame.
//      */
//     void update(float dt, World& world) override;

//     /**
//      * Draw the child and its debug hitbox.
//      */
//     void draw(sf::RenderWindow& window,
//               bool debugHitboxes,
//               bool debugFull) const override;

//     /**
//      * Damage from non-snowball sources kills the child.
//      */
//     void takeDamage(int amount) override;

//     const char* typeName() const override { return "MogeraChild"; }
//     const char* sheetName() const override { return "MogeraChild.png"; }

//     /**
//      * Single-hit snowball encasing.
//      */
//     bool onSnowballHit(World& world) override;

//     /**
//      * Gems dropped when this child dies.
//      */
//     int getGemDrop() const { return 5; }

//     /**
//      * Score awarded when this child dies.
//      */
//     int getScoreDrop() const { return pointValueRandom(); }

// protected:
//     void aiUpdate(float dt, World& world) override;

// private:
//     float baseSpeed_ = 90.f;
// };

#pragma once
#include <SFML/Graphics.hpp>
#include "Enemy.h"

/**
 * MogeraChild - A small enemy spawned when a MogeraEgg hatches.
 * Moves horizontally left or right, affected by gravity, bounces off walls.
 * Can be encased by a single snowball hit (standard chain mechanic applies).
 * Inherits from Enemy base class.
 */
class MogeraChild : public Enemy
{
public:
    // Maximum animation frames for walk cycle
    static const int MAX_WALK_FRAMES = 4;

    /**
     * Constructor.
     * @param startX   Spawn X position (where egg hatched)
     * @param startY   Spawn Y position (where egg hatched)
     * @param goRight  true = move right initially, false = move left
     */
    MogeraChild(float startX, float startY, bool goRight);

    /** Destructor */
    virtual ~MogeraChild();

    /**
     * Update logic each frame: movement, gravity, animation, encasing shake timer.
     * @param dt Delta time in seconds since last frame.
     */
    virtual void update(float dt) override;

    /**
     * Draw the child sprite (or encased sprite) and optionally the debug hitbox.
     * @param window  The SFML render window.
     * @param debug   If true, draws the red hitbox outline.
     */
    virtual void draw(sf::RenderWindow& window, bool debug) override;

    /**
     * Returns the axis-aligned bounding box used for collision detection.
     */
    virtual sf::FloatRect getHitBox() const override;

    /**
     * Returns true if this child is still alive (not dead and not fully processed).
     */
    virtual bool isAlive() const override;

    /**
     * Apply damage (snowball hit). 1 hit = fully encased for MogeraChild.
     * @param amount Amount of damage (usually 1 per snowball hit).
     */
    virtual void takeDamage(int amount) override;

    /**
     * Returns the gem reward when this child is killed via chain roll.
     */
    virtual int getGemDrop() const override;

    /**
     * Returns a random score in range [100, 300] for killing this child.
     */
    virtual int getScoreDrop() const override;

    /**
     * Returns true if this enemy can currently be encased (always true for MogeraChild).
     */
    virtual bool isEncaseable() const override;

    /**
     * Returns true if this enemy is currently fully encased in snow.
     */
    bool isEncased() const;

    /**
     * Called by the snowball/rolling system when this child is fully encased.
     * Transitions internal state to ENCASED.
     */
    void encase();

    /**
     * Notify that the encased snowball has started rolling (handled externally).
     * Sets alive to false so this object can be cleaned up.
     */
    void onRolled();

    /**
     * Set platform Y positions so the child can land on them.
     * @param ys     Array of platform top-Y values
     * @param count  Number of platforms
     */
    void setPlatforms(float* ys, float* xs, float* widths, int count);

    /** Returns current X position */
    float getX() const;

    /** Returns current Y position */
    float getY() const;

    /** Set the texture for normal walking state */
    void setWalkTexture(sf::Texture& tex);

    /** Set the texture for encased (snow-covered) state */
    void setEncasedTexture(sf::Texture& tex);

private:
    // ── Position & Physics ──────────────────────────────────────────────
    float mX;           ///< Current X position (top-left of sprite)
    float mY;           ///< Current Y position (top-left of sprite)
    float mVelocityX;   ///< Horizontal velocity (px/sec)
    float mVelocityY;   ///< Vertical velocity (px/sec), positive = downward
    bool  mOnGround;    ///< True when standing on a platform or ground

    // ── State ────────────────────────────────────────────────────────────
    enum State { WALKING, ENCASED, SHAKE, DEAD };
    State mState;
    bool  mAlive;

    // ── Direction ────────────────────────────────────────────────────────
    bool mFacingRight;  ///< True = moving right, False = moving left

    // ── Stats ─────────────────────────────────────────────────────────────
    int mHealth;        ///< Current HP (starts at 1)
    static const int MAX_HEALTH = 1;

    // ── Shake (escape from encasing if not rolled) ─────────────────────
    float mShakeTimer;          ///< Counts up while encased
    static constexpr float SHAKE_DURATION = 5.0f; ///< Seconds until shakes free

    // ── Animation ────────────────────────────────────────────────────────
    float mAnimTimer;           ///< Time accumulator for frame switching
    int   mFrameIndex;          ///< Current animation frame index
    static constexpr float FRAME_DURATION = 0.15f; ///< Seconds per walk frame

    // ── Platform Data (raw arrays, no STL) ──────────────────────────────
    static const int MAX_PLATFORMS = 16;
    float mPlatformTopY[MAX_PLATFORMS];
    float mPlatformLeftX[MAX_PLATFORMS];
    float mPlatformWidth[MAX_PLATFORMS];
    int   mPlatformCount;

    // ── Sprite & Textures ────────────────────────────────────────────────
    sf::Sprite   mSprite;
    sf::Texture* mWalkTexture;    ///< Pointer to walk texture (not owned)
    sf::Texture* mEncasedTexture; ///< Pointer to encased texture (not owned)

    // ── Hitbox Debug ─────────────────────────────────────────────────────
    sf::RectangleShape mDebugRect;

    // ── Constants ────────────────────────────────────────────────────────
    static constexpr float MOVE_SPEED   = 90.0f;   ///< px/sec horizontal
    static constexpr float GRAVITY      = 980.0f;  ///< px/sec²
    static constexpr float SPRITE_W     = 24.0f;
    static constexpr float SPRITE_H     = 24.0f;
    static constexpr float SCREEN_LEFT  = 0.0f;
    static constexpr float SCREEN_RIGHT = 800.0f;
    static constexpr float GROUND_Y     = 560.0f;  ///< Fallback floor Y

    // ── Private helpers ───────────────────────────────────────────────────
    /** Apply gravity and resolve platform/ground collisions */
    void applyGravityAndLand(float dt);

    /** Update sprite frame and facing direction */
    void updateAnimation(float dt);
};