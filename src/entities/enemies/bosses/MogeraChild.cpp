// #include "MogeraChild.h"

// #include <cmath>
// #include <cstdlib>
// #include "../../../core/Constants.h"
// #include "../../../levels/World.h"
// #include "../../Player.h"

// MogeraChild::MogeraChild(ColorVariant variant, float xVelocity)
//     : Enemy(variant, /*hitsToEncase=*/1) {
//     size_ = { 24.f, 24.f };
//     baseSpeed_ = 90.f;
//     setPointRange(100, 300);
//     if (std::abs(xVelocity) < 0.1f) {
//         vel_.x = (std::rand() % 2 == 0) ? baseSpeed_ : -baseSpeed_;
//     } else {
//         vel_.x = xVelocity;
//     }
// }

// void MogeraChild::update(float dt, World& world) {
//     Enemy::update(dt, world);
// }

// void MogeraChild::aiUpdate(float dt, World& world) {
//     if (encased_) return;

//     float previousX = pos_.x;
//     vel_.y += constants::GRAVITY * dt;
//     world.moveAndCollide(*this, dt);
//     onGround_ = (vel_.y == 0.f);

//     if (pos_.x <= 0.f) {
//         pos_.x = 0.f;
//         vel_.x = baseSpeed_;
//     } else if (pos_.x + size_.x >= constants::PLAY_W) {
//         pos_.x = constants::PLAY_W - size_.x;
//         vel_.x = -baseSpeed_;
//     } else if (std::abs(pos_.x - previousX) < 0.01f) {
//         vel_.x = -vel_.x;
//     }

//     HitBox box = hitbox();
//     for (std::size_t i = 0; i < world.playerCount(); ++i) {
//         Player* p = world.player(i);
//         if (!p->alive() || p->isInvulnerable()) continue;
//         if (!box.intersects(p->hitbox())) continue;
//         p->takeDamage();
//     }
// }

// void MogeraChild::draw(sf::RenderWindow& window,
//                        bool debugHitboxes,
//                        bool debugFull) const {
//     drawSprite(window);
//     if (debugHitboxes || debugFull) drawHitBox(window, hitbox(), sf::Color::Red);
// }

// void MogeraChild::takeDamage(int amount) {
//     if (amount > 0) alive_ = false;
// }

// bool MogeraChild::onSnowballHit(World& world) {
//     return Enemy::onSnowballHit(world);
// }

#include "MogeraChild.h"
#include <cstdlib>  // rand()
#include <cmath>    // fabsf

// ─────────────────────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────────────────────
MogeraChild::MogeraChild(float startX, float startY, bool goRight)
    : mX(startX)
    , mY(startY)
    , mVelocityX(goRight ? MOVE_SPEED : -MOVE_SPEED)
    , mVelocityY(0.0f)
    , mOnGround(false)
    , mState(WALKING)
    , mAlive(true)
    , mFacingRight(goRight)
    , mHealth(MAX_HEALTH)
    , mShakeTimer(0.0f)
    , mAnimTimer(0.0f)
    , mFrameIndex(0)
    , mPlatformCount(0)
    , mWalkTexture(nullptr)
    , mEncasedTexture(nullptr)
{
    // Initialise platform arrays to zero
    for (int i = 0; i < MAX_PLATFORMS; ++i)
    {
        mPlatformTopY[i]  = 0.0f;
        mPlatformLeftX[i] = 0.0f;
        mPlatformWidth[i] = 0.0f;
    }

    // Debug hitbox rectangle (red outline, no fill)
    mDebugRect.setSize(sf::Vector2f(SPRITE_W, SPRITE_H));
    mDebugRect.setFillColor(sf::Color::Transparent);
    mDebugRect.setOutlineColor(sf::Color::Red);
    mDebugRect.setOutlineThickness(1.0f);

    // Default sprite size
    mSprite.setTextureRect(sf::IntRect(0, 0, (int)SPRITE_W, (int)SPRITE_H));
}

// ─────────────────────────────────────────────────────────────────────────────
// Destructor
// ─────────────────────────────────────────────────────────────────────────────
MogeraChild::~MogeraChild()
{
    // Textures are not owned — do not delete
}

// ─────────────────────────────────────────────────────────────────────────────
// update
// ─────────────────────────────────────────────────────────────────────────────
void MogeraChild::update(float dt)
{
    if (!mAlive) return;

    switch (mState)
    {
    case WALKING:
    {
        // Horizontal movement
        mX += mVelocityX * dt;

        // Bounce off screen edges
        if (mX < SCREEN_LEFT)
        {
            mX = SCREEN_LEFT;
            mVelocityX = MOVE_SPEED;
            mFacingRight = true;
        }
        else if (mX + SPRITE_W > SCREEN_RIGHT)
        {
            mX = SCREEN_RIGHT - SPRITE_W;
            mVelocityX = -MOVE_SPEED;
            mFacingRight = false;
        }

        // Gravity + landing
        applyGravityAndLand(dt);

        // Animate
        updateAnimation(dt);
        break;
    }

    case ENCASED:
    {
        // Count up; if not rolled in time, shake free
        mShakeTimer += dt;
        if (mShakeTimer >= SHAKE_DURATION)
        {
            // Shake free — return to walking
            mState       = WALKING;
            mHealth      = MAX_HEALTH;
            mShakeTimer  = 0.0f;
            mVelocityX   = mFacingRight ? MOVE_SPEED : -MOVE_SPEED;
        }
        // No movement while encased (the rolling system handles it)
        break;
    }

    case SHAKE:
        // Brief transition handled above; nothing extra needed
        break;

    case DEAD:
        mAlive = false;
        break;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// draw
// ─────────────────────────────────────────────────────────────────────────────
void MogeraChild::draw(sf::RenderWindow& window, bool debug)
{
    if (!mAlive) return;

    // Choose texture based on state
    if (mState == ENCASED)
    {
        if (mEncasedTexture)
            mSprite.setTexture(*mEncasedTexture);
    }
    else
    {
        if (mWalkTexture)
            mSprite.setTexture(*mWalkTexture);
    }

    // Set walk animation frame (each frame is SPRITE_W wide in a horizontal strip)
    if (mState == WALKING && mWalkTexture)
    {
        mSprite.setTextureRect(sf::IntRect(
            mFrameIndex * (int)SPRITE_W,
            0,
            (int)SPRITE_W,
            (int)SPRITE_H
        ));
    }

    // Flip sprite horizontally when facing left
    if (!mFacingRight)
    {
        mSprite.setScale(-1.0f, 1.0f);
        mSprite.setPosition(mX + SPRITE_W, mY);
    }
    else
    {
        mSprite.setScale(1.0f, 1.0f);
        mSprite.setPosition(mX, mY);
    }

    window.draw(mSprite);

    // Debug hitbox
    if (debug)
    {
        mDebugRect.setPosition(mX, mY);
        window.draw(mDebugRect);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// getHitBox
// ─────────────────────────────────────────────────────────────────────────────
sf::FloatRect MogeraChild::getHitBox() const
{
    return sf::FloatRect(mX, mY, SPRITE_W, SPRITE_H);
}

// ─────────────────────────────────────────────────────────────────────────────
// isAlive
// ─────────────────────────────────────────────────────────────────────────────
bool MogeraChild::isAlive() const
{
    return mAlive;
}

// ─────────────────────────────────────────────────────────────────────────────
// takeDamage
// ─────────────────────────────────────────────────────────────────────────────
void MogeraChild::takeDamage(int amount)
{
    if (!mAlive || mState == ENCASED) return;

    mHealth -= amount;
    if (mHealth <= 0)
    {
        // Fully encased on first hit
        encase();
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// getGemDrop
// ─────────────────────────────────────────────────────────────────────────────
int MogeraChild::getGemDrop() const
{
    return 5;
}

// ─────────────────────────────────────────────────────────────────────────────
// getScoreDrop
// ─────────────────────────────────────────────────────────────────────────────
int MogeraChild::getScoreDrop() const
{
    // Random score in [100, 300]
    return (rand() % 201) + 100;
}

// ─────────────────────────────────────────────────────────────────────────────
// isEncaseable
// ─────────────────────────────────────────────────────────────────────────────
bool MogeraChild::isEncaseable() const
{
    return (mState == WALKING);
}

// ─────────────────────────────────────────────────────────────────────────────
// isEncased
// ─────────────────────────────────────────────────────────────────────────────
bool MogeraChild::isEncased() const
{
    return (mState == ENCASED);
}

// ─────────────────────────────────────────────────────────────────────────────
// encase
// ─────────────────────────────────────────────────────────────────────────────
void MogeraChild::encase()
{
    if (mState == WALKING)
    {
        mState      = ENCASED;
        mVelocityX  = 0.0f;
        mShakeTimer = 0.0f;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// onRolled
// ─────────────────────────────────────────────────────────────────────────────
void MogeraChild::onRolled()
{
    mState = DEAD;
    mAlive = false;
}

// ─────────────────────────────────────────────────────────────────────────────
// setPlatforms
// ─────────────────────────────────────────────────────────────────────────────
void MogeraChild::setPlatforms(float* ys, float* xs, float* widths, int count)
{
    mPlatformCount = (count < MAX_PLATFORMS) ? count : MAX_PLATFORMS;
    for (int i = 0; i < mPlatformCount; ++i)
    {
        mPlatformTopY[i]  = ys[i];
        mPlatformLeftX[i] = xs[i];
        mPlatformWidth[i] = widths[i];
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// getX / getY
// ─────────────────────────────────────────────────────────────────────────────
float MogeraChild::getX() const { return mX; }
float MogeraChild::getY() const { return mY; }

// ─────────────────────────────────────────────────────────────────────────────
// setWalkTexture / setEncasedTexture
// ─────────────────────────────────────────────────────────────────────────────
void MogeraChild::setWalkTexture(sf::Texture& tex)    { mWalkTexture    = &tex; }
void MogeraChild::setEncasedTexture(sf::Texture& tex) { mEncasedTexture = &tex; }

// ─────────────────────────────────────────────────────────────────────────────
// applyGravityAndLand  (private)
// ─────────────────────────────────────────────────────────────────────────────
void MogeraChild::applyGravityAndLand(float dt)
{
    mOnGround = false;

    // Apply gravity
    mVelocityY += GRAVITY * dt;
    mY         += mVelocityY * dt;

    // Check platform landings
    float childBottom = mY + SPRITE_H;

    for (int i = 0; i < mPlatformCount; ++i)
    {
        float platTop   = mPlatformTopY[i];
        float platLeft  = mPlatformLeftX[i];
        float platRight = platLeft + mPlatformWidth[i];

        // Is child horizontally over this platform?
        bool overPlatform = (mX + SPRITE_W > platLeft) && (mX < platRight);

        if (overPlatform)
        {
            // Landing check: was above last frame, now at or below platform top
            if (childBottom >= platTop && mVelocityY > 0.0f &&
                childBottom <= platTop + 20.0f) // 20px tolerance
            {
                mY         = platTop - SPRITE_H;
                mVelocityY = 0.0f;
                mOnGround  = true;
            }
        }
    }

    // Fallback ground
    if (mY + SPRITE_H >= GROUND_Y)
    {
        mY         = GROUND_Y - SPRITE_H;
        mVelocityY = 0.0f;
        mOnGround  = true;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// updateAnimation  (private)
// ─────────────────────────────────────────────────────────────────────────────
void MogeraChild::updateAnimation(float dt)
{
    mAnimTimer += dt;
    if (mAnimTimer >= FRAME_DURATION)
    {
        mAnimTimer  = 0.0f;
        mFrameIndex = (mFrameIndex + 1) % MAX_WALK_FRAMES;
    }
}