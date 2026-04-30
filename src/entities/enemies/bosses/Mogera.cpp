// #include "Mogera.h"

// #include "MogeraChild.h"
// #include "../../../core/Constants.h"
// #include "../../../levels/World.h"
// #include "../../Player.h"
// #include <SFML/Graphics/CircleShape.hpp>
// #include <SFML/Graphics/RectangleShape.hpp>
// #include <SFML/Graphics/Text.hpp>
// #include <cmath>
// #include <cstdlib>

// Mogera::Mogera()
//     : Boss(/*maxHp=*/20,
//            /*gemReward=*/200,
//            /*scoreReward=*/5000) {
//     size_ = { 80.f, 100.f };
//     pos_ = { 700.f, 300.f };
//     for (int i = 0; i < MAX_EGGS; ++i) {
//         eggs_[i].active = false;
//         eggs_[i].state = EggState::FALLING;
//     }
// }

// void Mogera::update(float dt, World& world) {
//     if (hp_ <= 0) return;

//     if (!initialized_) {
//         float rightmostX = -1.f;
//         float spawnY = 300.f;
//         for (std::size_t i = 0; i < world.platformCount(); ++i) {
//             HitBox plat = world.platform(i)->hitbox();
//             if (plat.x > rightmostX) {
//                 rightmostX = plat.x;
//                 spawnY = plat.y - size_.y;
//             }
//         }
//         if (rightmostX >= 0.f) {
//             pos_.x = std::min(rightmostX, constants::PLAY_W - size_.x);
//             pos_.y = spawnY;
//         }
//         originX_ = pos_.x;
//         initialized_ = true;
//     }

//     if (!healthLabelReady_) {
//         sf::Font& font = world.app().assets().getFont("game.ttf");
//         healthLabel_.setFont(font);
//         healthLabel_.setCharacterSize(16);
//         healthLabel_.setString("MOGERA");
//         healthLabel_.setFillColor(sf::Color::White);
//         healthLabel_.setStyle(sf::Text::Bold);
//         healthLabelReady_ = true;
//     }

//     updateSway(dt);
//     updateEggs(dt, world);

//     float interval = (hp_ <= 10) ? 1.5f : 3.0f;
//     spawnTimer_ += dt;
//     if (spawnTimer_ >= interval) {
//         spawnTimer_ = 0.f;
//         spawnEgg();
//     }

//     int count = 0;
//     for (std::size_t i = 0; i < world.enemyCount(); ++i) {
//         if (std::strcmp(world.enemyAt(i)->typeName(), "MogeraChild") == 0) {
//             ++count;
//         }
//     }
//     activeChildCount_ = count;

//     chooseAnimationClip();
//     animator_.update(dt);
// }

// void Mogera::updateSway(float dt) {
//     float speed = (hp_ <= 10) ? 40.f : 20.f;
//     swayTimer_ += dt;
//     if (swayTimer_ >= 1.5f) {
//         swayTimer_ = 0.f;
//         swayRight_ = !swayRight_;
//     }

//     if (swayRight_) pos_.x += speed * dt;
//     else           pos_.x -= speed * dt;

//     if (pos_.x > originX_ + 10.f) pos_.x = originX_ + 10.f;
//     if (pos_.x < originX_ - 10.f) pos_.x = originX_ - 10.f;
// }

// void Mogera::spawnEgg() {
//     if (eggCount_ >= MAX_EGGS) return;
//     for (int i = 0; i < MAX_EGGS; ++i) {
//         if (!eggs_[i].active) {
//             eggs_[i].active = true;
//             eggs_[i].x = pos_.x + (std::rand() % 41 - 20);
//             eggs_[i].y = pos_.y + 20.f;
//             eggs_[i].velocityY = 0.f;
//             eggs_[i].state = EggState::FALLING;
//             eggs_[i].crackTimer = 0.f;
//             eggs_[i].animTimer = 0.f;
//             eggs_[i].frameIndex = 0;
//             ++eggCount_;
//             break;
//         }
//     }
// }

// void Mogera::updateEggs(float dt, World& world) {
//     for (int i = 0; i < MAX_EGGS; ++i) {
//         if (!eggs_[i].active) continue;

//         if (eggs_[i].state == EggState::FALLING) {
//             eggs_[i].velocityY += constants::GRAVITY * dt;
//             eggs_[i].y += eggs_[i].velocityY * dt;
//             HitBox eggBox(eggs_[i].x, eggs_[i].y, 20.f, 20.f);

//             for (std::size_t p = 0; p < world.playerCount(); ++p) {
//                 Player* player = world.player(p);
//                 if (!player->alive() || player->isInvulnerable()) continue;
//                 if (eggBox.intersects(player->hitbox())) {
//                     player->takeDamage();
//                     eggs_[i].state = EggState::CRACKING;
//                 }
//             }

//             for (std::size_t j = 0; j < world.platformCount(); ++j) {
//                 if (eggBox.intersects(world.platform(j)->hitbox())) {
//                     eggs_[i].state = EggState::CRACKING;
//                     eggs_[i].y = world.platform(j)->hitbox().y - 20.f;
//                     break;
//                 }
//             }

//             if (eggs_[i].y + 20.f >= constants::PLAY_H) {
//                 eggs_[i].state = EggState::CRACKING;
//                 eggs_[i].y = constants::PLAY_H - 20.f;
//             }
//         } else if (eggs_[i].state == EggState::CRACKING) {
//             eggs_[i].crackTimer += dt;
//             eggs_[i].animTimer += dt;
//             if (eggs_[i].animTimer >= 0.13f) {
//                 eggs_[i].animTimer = 0.f;
//                 eggs_[i].frameIndex = (eggs_[i].frameIndex + 1) % 3;
//             }
//             if (eggs_[i].crackTimer >= 0.4f) {
//                 eggs_[i].state = EggState::HATCHED;
//                 eggs_[i].active = false;
//                 --eggCount_;

//                 if (activeChildCount_ < 8) {
//                     float vx = (std::rand() % 2 == 0) ? 90.f : -90.f;
//                     auto* child = new MogeraChild(ColorVariant::Red, vx);
//                     child->setPosition({ eggs_[i].x, eggs_[i].y });
//                     world.spawnEnemy(child);
//                 }
//             }
//         }
//     }
// }

// void Mogera::draw(sf::RenderWindow& window,
//                   bool debugHitboxes,
//                   bool debugFull) const {
//     drawSprite(window);
//     drawHealthBar(window);

//     for (int i = 0; i < MAX_EGGS; ++i) {
//         if (!eggs_[i].active) continue;
//         sf::CircleShape egg(10.f);
//         egg.setPosition({ eggs_[i].x, eggs_[i].y });
//         egg.setFillColor(eggs_[i].state == EggState::CRACKING ? sf::Color(255, 210, 120) : sf::Color::White);
//         window.draw(egg);
//     }

//     if (debugHitboxes || debugFull) drawHitBox(window, hitbox(), sf::Color::Red);
// }

// void Mogera::drawHealthBar(sf::RenderWindow& window) const {
//     float barWidth = 200.f;
//     float barHeight = 15.f;
//     float x = constants::WINDOW_W / 2.f - barWidth / 2.f;
//     float y = 20.f;

//     sf::RectangleShape bg({ barWidth, barHeight });
//     bg.setPosition({ x, y });
//     bg.setFillColor(sf::Color(50, 50, 50));
//     window.draw(bg);

//     float fill = barWidth * (static_cast<float>(hp_) / 20.f);
//     sf::RectangleShape fg({ fill, barHeight });
//     fg.setPosition({ x, y });
//     fg.setFillColor(sf::Color::Red);
//     window.draw(fg);

//     if (healthLabelReady_) {
//         sf::FloatRect bounds = healthLabel_.getLocalBounds();
//         healthLabel_.setPosition({ x + barWidth / 2.f - bounds.width / 2.f,
//                                    y - bounds.height - 4.f });
//         window.draw(healthLabel_);
//     }
// }

#include "Mogera.h"
#include <cstdlib>   // rand()
#include <cmath>     // fabsf

// ─────────────────────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────────────────────
Mogera::Mogera(float spawnX, float spawnY)
    : mX(800.0f * 0.5f - 40.0f)    // Spawn at center of screen
    , mY(200.0f)                    // Spawn near top area
    , mOriginX(800.0f * 0.5f - 40.0f)  // Center as vertical origin
    , mCurrentHP(MAX_HP)
    , mPhase(1)
    , mAlive(true)
    , mDying(false)
    , mDeathAnimTimer(0.0f)
    , mDeathFrameIndex(0)
    , mDeathComplete(false)
    , mSwayTimer(0.0f)
    , mSwayDown(true)
    , mAnimTimer(0.0f)
    , mFrameIndex(0)
    , mEggSpawnTimer(0.0f)
    , mEggSpawnInterval(3.0f)
    , mEggCount(0)
    , mChildCount(0)
    , mActiveChildCount(0)
    , mPlatformCount(0)
    , mTexIdle(nullptr)
    , mTexAngry(nullptr)
    , mTexEgg(nullptr)
    , mTexEggCrack(nullptr)
    , mTexDeath(nullptr)
    , mTexChildWalk(nullptr)
    , mTexChildEncased(nullptr)
    , mFontLoaded(false)
{
    // Initialise eggs array
    for (int i = 0; i < MAX_EGGS; ++i)
    {
        mEggs[i].active     = false;
        mEggs[i].x          = 0.0f;
        mEggs[i].y          = 0.0f;
        mEggs[i].velocityX  = 0.0f;  // Horizontal rolling velocity
        mEggs[i].crackTimer = 0.0f;
        mEggs[i].animTimer  = 0.0f;
        mEggs[i].frameIndex = 0;
        mEggs[i].state      = EggState::FALLING;
    }

    // Initialise children pointers
    for (int i = 0; i < MAX_CHILDREN; ++i)
        mChildren[i] = nullptr;

    // Initialise platform arrays
    for (int i = 0; i < MAX_PLATFORMS; ++i)
    {
        mPlatformTopY[i]  = 0.0f;
        mPlatformLeftX[i] = 0.0f;
        mPlatformWidth[i] = 0.0f;
    }

    // Health bar setup
    mHPBarBackground.setSize(sf::Vector2f(200.0f, 18.0f));
    mHPBarBackground.setFillColor(sf::Color(60, 60, 60));
    mHPBarBackground.setPosition(300.0f, 20.0f); // top-center (800/2 - 100)

    mHPBarFill.setSize(sf::Vector2f(200.0f, 18.0f));
    mHPBarFill.setFillColor(sf::Color(200, 30, 30));
    mHPBarFill.setPosition(300.0f, 20.0f);

    // Try loading font (optional — gracefully handle missing font)
    mFontLoaded = mFont.loadFromFile("assets/fonts/game.ttf");
    if (mFontLoaded)
    {
        mHPLabel.setFont(mFont);
        mHPLabel.setString("MOGERA");
        mHPLabel.setCharacterSize(14);
        mHPLabel.setFillColor(sf::Color::White);
        mHPLabel.setPosition(370.0f, 4.0f);
    }

    // Debug hitbox
    mDebugRect.setFillColor(sf::Color::Transparent);
    mDebugRect.setOutlineColor(sf::Color::Red);
    mDebugRect.setOutlineThickness(2.0f);
    mDebugRect.setSize(sf::Vector2f(60.0f, 90.0f));
}

// ─────────────────────────────────────────────────────────────────────────────
// Destructor
// ─────────────────────────────────────────────────────────────────────────────
Mogera::~Mogera()
{
    for (int i = 0; i < MAX_CHILDREN; ++i)
    {
        if (mChildren[i] != nullptr)
        {
            delete mChildren[i];
            mChildren[i] = nullptr;
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// update
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::update(float dt)
{
    if (!mAlive) return;

    if (mDying)
    {
        updateDeathAnim(dt);
        return;
    }

    updateSway(dt);
    updateEggSpawn(dt);
    updateEggs(dt);
    updateChildren(dt);
    checkPhaseTransition();

    // Tick body animation
    float frameDur = (mPhase == 2) ? ANGRY_FRAME_DUR : IDLE_FRAME_DUR;
    int   frameMax = (mPhase == 2) ? ANGRY_FRAMES    : IDLE_FRAMES;

    mAnimTimer += dt;
    if (mAnimTimer >= frameDur)
    {
        mAnimTimer  = 0.0f;
        mFrameIndex = (mFrameIndex + 1) % frameMax;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// draw
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::draw(sf::RenderWindow& window, bool debug)
{
    if (!mAlive && mDeathComplete) return;

    // ── Draw children first (behind boss) ──
    drawChildren(window, debug);

    // ── Draw eggs ──
    drawEggs(window, debug);

    // ── Draw Mogera body ──
    sf::Texture* tex = nullptr;

    if (mDying)
    {
        tex = mTexDeath;
    }
    else if (mPhase == 2)
    {
        tex = mTexAngry ? mTexAngry : mTexIdle;
    }
    else
    {
        tex = mTexIdle;
    }

    if (tex)
    {
        mSprite.setTexture(*tex);
        int frameW = (int)SPRITE_W;
        int frameH = (int)SPRITE_H;
        mSprite.setTextureRect(sf::IntRect(mFrameIndex * frameW, 0, frameW, frameH));
        mSprite.setPosition(mX, mY);
        window.draw(mSprite);
    }
    else
    {
        // Fallback: draw a coloured rectangle so the boss is visible without assets
        sf::RectangleShape fallback(sf::Vector2f(SPRITE_W, SPRITE_H));
        fallback.setFillColor(sf::Color(160, 32, 240));
        fallback.setPosition(mX, mY);
        window.draw(fallback);
    }

    // ── Health bar ──
    if (!mDying)
        drawHealthBar(window);

    // ── Debug hitbox ──
    if (debug)
    {
        sf::FloatRect hb = getHitBox();
        mDebugRect.setPosition(hb.left, hb.top);
        mDebugRect.setSize(sf::Vector2f(hb.width, hb.height));
        window.draw(mDebugRect);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// getHitBox
// ─────────────────────────────────────────────────────────────────────────────
sf::FloatRect Mogera::getHitBox() const
{
    // Inset 10px from left/right, 5px from top, 5px from bottom
    return sf::FloatRect(mX + 10.0f, mY + 5.0f, 60.0f, 90.0f);
}

// ─────────────────────────────────────────────────────────────────────────────
// isAlive
// ─────────────────────────────────────────────────────────────────────────────
bool Mogera::isAlive() const
{
    return mAlive;
}

// ─────────────────────────────────────────────────────────────────────────────
// takeDamage
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::takeDamage(int amount)
{
    if (!mAlive || mDying) return;

    mCurrentHP -= amount;
    if (mCurrentHP < 0) mCurrentHP = 0;

    checkPhaseTransition();

    if (mCurrentHP <= 0)
    {
        mDying         = true;
        mDeathAnimTimer= 0.0f;
        mDeathFrameIndex = 0;
        // Stop spawning eggs
        mEggSpawnTimer = 0.0f;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// getGemDrop / getScoreDrop
// ─────────────────────────────────────────────────────────────────────────────
int Mogera::getGemDrop()   const { return 200; }
int Mogera::getScoreDrop() const { return 5000; }

// ─────────────────────────────────────────────────────────────────────────────
// isEncaseable
// ─────────────────────────────────────────────────────────────────────────────
bool Mogera::isEncaseable() const { return false; }

// ─────────────────────────────────────────────────────────────────────────────
// setPlatforms
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::setPlatforms(float* ys, float* xs, float* widths, int count)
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
// decrementChildCount
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::decrementChildCount()
{
    if (mActiveChildCount > 0)
        --mActiveChildCount;
}

// ─────────────────────────────────────────────────────────────────────────────
// Texture setters
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::setIdleTexture(sf::Texture& t)        { mTexIdle         = &t; }
void Mogera::setAngryTexture(sf::Texture& t)       { mTexAngry        = &t; }
void Mogera::setEggTexture(sf::Texture& t)         { mTexEgg          = &t; }
void Mogera::setEggCrackTexture(sf::Texture& t)    { mTexEggCrack     = &t; }
void Mogera::setDeathTexture(sf::Texture& t)       { mTexDeath        = &t; }
void Mogera::setChildWalkTexture(sf::Texture& t)   { mTexChildWalk    = &t; }
void Mogera::setChildEncasedTexture(sf::Texture& t){ mTexChildEncased = &t; }

// ─────────────────────────────────────────────────────────────────────────────
// getChild / getChildCount
// ─────────────────────────────────────────────────────────────────────────────
MogeraChild* Mogera::getChild(int index)
{
    if (index < 0 || index >= mChildCount) return nullptr;
    return mChildren[index];
}

int Mogera::getChildCount() const { return mChildCount; }

// ─────────────────────────────────────────────────────────────────────────────
// isDeathComplete / getX / getY
// ─────────────────────────────────────────────────────────────────────────────
bool  Mogera::isDeathComplete() const { return mDeathComplete; }
float Mogera::getX()            const { return mX; }
float Mogera::getY()            const { return mY; }

// ═════════════════════════════════════════════════════════════════════════════
// PRIVATE HELPERS
// ═════════════════════════════════════════════════════════════════════════════

// ─────────────────────────────────────────────────────────────────────────────
// updateSway
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::updateSway(float dt)
{
    // Vertical up/down movement instead of horizontal
    float speed = (mPhase == 2) ? SWAY_SPEED * 2.0f : SWAY_SPEED;

    mSwayTimer += dt;
    if (mSwayTimer >= SWAY_INTERVAL)
    {
        mSwayTimer = 0.0f;
        mSwayDown = !mSwayDown;  // Toggle between up and down
    }

    if (mSwayDown)
        mY += speed * dt;  // Move down
    else
        mY -= speed * dt;  // Move up

    // Clamp to vertical range around origin
    if (mY > mOriginX + SWAY_RANGE) mY = mOriginX + SWAY_RANGE;
    if (mY < mOriginX - SWAY_RANGE) mY = mOriginX - SWAY_RANGE;
}

// ─────────────────────────────────────────────────────────────────────────────
// updateEggSpawn
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::updateEggSpawn(float dt)
{
    if (mDying) return;
    if (mEggCount >= MAX_EGGS) return;

    mEggSpawnTimer += dt;
    if (mEggSpawnTimer >= mEggSpawnInterval)
    {
        mEggSpawnTimer = 0.0f;

        // Find a free egg slot
        for (int i = 0; i < MAX_EGGS; ++i)
        {
            if (!mEggs[i].active)
            {
                // Spawn egg from Mogera's right side, rolling forward
                mEggs[i].x          = mX + SPRITE_W;  // Start at right edge
                mEggs[i].y          = mY + SPRITE_H * 0.5f;  // Middle height
                mEggs[i].velocityX  = 200.0f;  // Roll forward to the right
                mEggs[i].crackTimer = 0.0f;
                mEggs[i].animTimer  = 0.0f;
                mEggs[i].frameIndex = 0;
                mEggs[i].active     = true;
                mEggs[i].state      = EggState::FALLING;  // Using FALLING for rolling eggs
                ++mEggCount;
                break;
            }
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// updateEggs
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::updateEggs(float dt)
{
    static constexpr float EGG_W    = 20.0f;
    static constexpr float SCREEN_W = 800.0f;

    for (int i = 0; i < MAX_EGGS; ++i)
    {
        if (!mEggs[i].active) continue;

        MogeraEgg& egg = mEggs[i];

        switch (egg.state)
        {
        case EggState::FALLING:  // Actually ROLLING horizontally
        {
            // Roll horizontally
            egg.x += egg.velocityX * dt;

            // Egg travels until it leaves the screen or after set distance
            if (egg.x > SCREEN_W + EGG_W || egg.x < -EGG_W)
            {
                // Out of bounds - deactivate
                egg.active = false;
                --mEggCount;
            }
            else
            {
                // Randomly transition to cracking (after rolling some distance)
                // Or after 2 seconds of rolling
                static float rollTimer[MAX_EGGS] = {0.0f};
                rollTimer[i] += dt;
                if (rollTimer[i] >= 2.0f)
                {
                    egg.state = EggState::CRACKING;
                    egg.crackTimer = 0.0f;
                    egg.frameIndex = 0;
                    egg.animTimer  = 0.0f;
                    rollTimer[i] = 0.0f;
                }
            }
            break;
        }

        case EggState::CRACKING:
        {
            egg.crackTimer += dt;
            egg.animTimer  += dt;

            // Advance crack animation (3 frames)
            if (egg.animTimer >= EGG_FRAME_DUR)
            {
                egg.animTimer = 0.0f;
                if (egg.frameIndex < EGG_CRACK_FRAMES - 1)
                    ++egg.frameIndex;
            }

            // After crack duration, hatch
            if (egg.crackTimer >= EGG_CRACK_DURATION)
            {
                egg.state = EggState::HATCHED;
            }
            break;
        }

        case EggState::HATCHED:
        {
            // Spawn child if under cap
            spawnChildAt(egg.x, egg.y);

            // Deactivate egg slot
            egg.active = false;
            --mEggCount;
            break;
        }
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// spawnChildAt
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::spawnChildAt(float x, float y)
{
    if (mActiveChildCount >= MAX_CHILDREN) return;

    // Find a free slot in the children array
    int slot = -1;
    for (int i = 0; i < MAX_CHILDREN; ++i)
    {
        if (mChildren[i] == nullptr || !mChildren[i]->isAlive())
        {
            // Reuse dead slot: delete old object first
            if (mChildren[i] != nullptr)
            {
                delete mChildren[i];
                mChildren[i] = nullptr;
                // mChildCount stays the same since we're reusing
            }
            slot = i;
            break;
        }
    }

    if (slot == -1) return; // No free slot (should not happen given cap check)

    bool goRight = (rand() % 2 == 0);
    mChildren[slot] = new MogeraChild(x, y, goRight);

    // Forward textures if available
    if (mTexChildWalk)    mChildren[slot]->setWalkTexture(*mTexChildWalk);
    if (mTexChildEncased) mChildren[slot]->setEncasedTexture(*mTexChildEncased);

    // Forward platform data
    if (mPlatformCount > 0)
        mChildren[slot]->setPlatforms(mPlatformTopY, mPlatformLeftX, mPlatformWidth, mPlatformCount);

    // Track slot usage
    if (slot >= mChildCount) mChildCount = slot + 1;
    ++mActiveChildCount;
}

// ─────────────────────────────────────────────────────────────────────────────
// updateChildren
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::updateChildren(float dt)
{
    for (int i = 0; i < mChildCount; ++i)
    {
        if (mChildren[i] != nullptr && mChildren[i]->isAlive())
        {
            mChildren[i]->update(dt);

            // Check if it just died this frame
            if (!mChildren[i]->isAlive())
            {
                if (mActiveChildCount > 0) --mActiveChildCount;
            }
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// drawEggs
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::drawEggs(sf::RenderWindow& window, bool debug)
{
    static constexpr float EGG_W = 20.0f;
    static constexpr float EGG_H = 20.0f;

    for (int i = 0; i < MAX_EGGS; ++i)
    {
        if (!mEggs[i].active) continue;

        const MogeraEgg& egg = mEggs[i];

        if (egg.state == EggState::FALLING && mTexEgg)
        {
            mEggSprite.setTexture(*mTexEgg);
            mEggSprite.setTextureRect(sf::IntRect(0, 0, (int)EGG_W, (int)EGG_H));
            mEggSprite.setPosition(egg.x, egg.y);
            window.draw(mEggSprite);
        }
        else if (egg.state == EggState::CRACKING && mTexEggCrack)
        {
            mEggSprite.setTexture(*mTexEggCrack);
            mEggSprite.setTextureRect(sf::IntRect(egg.frameIndex * (int)EGG_W, 0, (int)EGG_W, (int)EGG_H));
            mEggSprite.setPosition(egg.x, egg.y);
            window.draw(mEggSprite);
        }
        else if (egg.state != EggState::HATCHED)
        {
            // Fallback coloured rect
            sf::RectangleShape fallback(sf::Vector2f(EGG_W, EGG_H));
            fallback.setFillColor(sf::Color(240, 230, 100));
            fallback.setPosition(egg.x, egg.y);
            window.draw(fallback);
        }

        // Debug hitbox for egg (yellow)
        if (debug)
        {
            sf::RectangleShape dbg(sf::Vector2f(EGG_W, EGG_H));
            dbg.setFillColor(sf::Color::Transparent);
            dbg.setOutlineColor(sf::Color::Yellow);
            dbg.setOutlineThickness(1.0f);
            dbg.setPosition(egg.x, egg.y);
            window.draw(dbg);
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// drawChildren
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::drawChildren(sf::RenderWindow& window, bool debug)
{
    for (int i = 0; i < mChildCount; ++i)
    {
        if (mChildren[i] != nullptr && mChildren[i]->isAlive())
            mChildren[i]->draw(window, debug);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// drawHealthBar
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::drawHealthBar(sf::RenderWindow& window)
{
    // Background
    window.draw(mHPBarBackground);

    // Fill proportional to remaining HP
    float fillW = 200.0f * (static_cast<float>(mCurrentHP) / static_cast<float>(MAX_HP));
    if (fillW < 0.0f) fillW = 0.0f;
    mHPBarFill.setSize(sf::Vector2f(fillW, 18.0f));
    window.draw(mHPBarFill);

    // Label
    if (mFontLoaded)
        window.draw(mHPLabel);
}

// ─────────────────────────────────────────────────────────────────────────────
// updateDeathAnim
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::updateDeathAnim(float dt)
{
    mDeathAnimTimer += dt;
    if (mDeathAnimTimer >= DEATH_FRAME_DUR)
    {
        mDeathAnimTimer = 0.0f;
        ++mDeathFrameIndex;
        if (mDeathFrameIndex >= DEATH_FRAMES)
        {
            mDeathComplete = true;
            mAlive         = false;
        }
    }
    // Sync mFrameIndex to death frame for draw()
    mFrameIndex = mDeathFrameIndex;
}

// ─────────────────────────────────────────────────────────────────────────────
// checkPhaseTransition
// ─────────────────────────────────────────────────────────────────────────────
void Mogera::checkPhaseTransition()
{
    if (mPhase == 1 && mCurrentHP <= 10)
    {
        mPhase             = 2;
        mEggSpawnInterval  = 1.5f;  // Spawn twice as fast
        mEggSpawnTimer     = 0.0f;
        mAnimTimer         = 0.0f;
        mFrameIndex        = 0;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// findLandingY
// ─────────────────────────────────────────────────────────────────────────────
float Mogera::findLandingY(float eggX, float eggCurrentY)
{
    static constexpr float GROUND_Y = 560.0f;
    float best = GROUND_Y;

    for (int i = 0; i < mPlatformCount; ++i)
    {
        float platLeft  = mPlatformLeftX[i];
        float platRight = platLeft + mPlatformWidth[i];
        float platTop   = mPlatformTopY[i];

        // Egg must be horizontally over the platform and above it
        if (eggX >= platLeft && eggX <= platRight && platTop > eggCurrentY)
        {
            // Pick the highest platform that is still below current egg Y
            if (platTop < best)
                best = platTop;
        }
    }

    return best;
}