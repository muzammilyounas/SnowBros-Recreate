// #include "Gamakichi.h"

// #include "MogeraChild.h"
// #include "../../../core/Constants.h"
// #include "../../../levels/World.h"
// #include "../../Player.h"
// #include <SFML/Graphics/CircleShape.hpp>
// #include <SFML/Graphics/RectangleShape.hpp>
// #include <SFML/Graphics/Text.hpp>
// #include <cmath>

// #ifndef M_PI
// #define M_PI 3.14159265358979323846
// #endif

// Gamakichi::Gamakichi()
//     : Boss(/*maxHp=*/50,
//            /*gemReward=*/500,
//            /*scoreReward=*/10000) {
//     size_ = { 160.f, 160.f };
//     pos_ = { constants::PLAY_W / 2.f - 80.f, constants::PLAY_H + 80.f };
//     isEntering_ = true;
//     for (int i = 0; i < MAX_ROCKETS; ++i) {
//         rockets_[i].active = false;
//     }
// }

// void Gamakichi::update(float dt, World& world) {
//     if (hp_ <= 0) return;

//     if (!healthLabelReady_) {
//         sf::Font& font = world.app().assets().getFont("game.ttf");
//         healthLabel_.setFont(font);
//         healthLabel_.setCharacterSize(16);
//         healthLabel_.setString("GAMAKICHI");
//         healthLabel_.setFillColor(sf::Color::White);
//         healthLabel_.setStyle(sf::Text::Bold);
//         healthLabelReady_ = true;
//     }

//     if (isEntering_) {
//         updateEntry(dt);
//         return;
//     }

//     updateMovement(dt);
//     updateRockets(dt, world);

//     float attackInterval = (hp_ <= 15) ? 1.5f : (hp_ <= 34 ? 2.2f : 3.0f);
//     attackTimer_ += dt;
//     if (attackTimer_ >= attackInterval) {
//         attackTimer_ = 0.f;
//         fireVolley(world);
//     }

//     float childInterval = (hp_ <= 15) ? 2.5f : (hp_ <= 34 ? 4.0f : 6.0f);
//     int spawnCount = (hp_ <= 15) ? 3 : (hp_ <= 34 ? 2 : 1);
//     childSpawnTimer_ += dt;
//     if (childSpawnTimer_ >= childInterval) {
//         childSpawnTimer_ = 0.f;

//         int activeChildren = 0;
//         for (std::size_t i = 0; i < world.enemyCount(); ++i) {
//             if (std::strcmp(world.enemyAt(i)->typeName(), "MogeraChild") == 0) {
//                 ++activeChildren;
//             }
//         }
//         int remaining = 12 - activeChildren;
//         if (remaining > 0) {
//             int toSpawn = (spawnCount <= remaining) ? spawnCount : remaining;
//             for (int i = 0; i < toSpawn; ++i) {
//                 Vec2 childPos;
//                 float xVel = 0.f;
//                 if (i == 0) {
//                     childPos = { pos_.x - 20.f, pos_.y + 80.f };
//                     xVel = -110.f;
//                 } else if (i == 1) {
//                     childPos = { pos_.x + size_.x + 20.f, pos_.y + 80.f };
//                     xVel = 110.f;
//                 } else {
//                     childPos = { pos_.x + size_.x / 2.f, pos_.y + 10.f };
//                     xVel = 0.f;
//                 }
//                 auto* child = new MogeraChild(ColorVariant::Red, xVel);
//                 child->setPosition(childPos);
//                 world.spawnEnemy(child);
//             }
//         }
//     }

//     chooseAnimationClip();
//     animator_.update(dt);
// }

// void Gamakichi::updateEntry(float dt) {
//     pos_.y -= 80.f * dt;
//     if (pos_.y <= constants::PLAY_H - 300.f) {
//         pos_.y = constants::PLAY_H - 300.f;
//         isEntering_ = false;
//     }
// }

// void Gamakichi::updateMovement(float dt) {
//     float speed = (hp_ <= 15) ? 50.f : 25.f;
//     pos_.x += driftDir_ * speed * dt;
//     if (pos_.x < 50.f) {
//         pos_.x = 50.f;
//         driftDir_ = 1.f;
//     } else if (pos_.x > constants::PLAY_W - size_.x - 50.f) {
//         pos_.x = constants::PLAY_W - size_.x - 50.f;
//         driftDir_ = -1.f;
//     }
// }

// void Gamakichi::spawnRocket(float startX, float startY, float vX, float vY) {
//     if (rocketCount_ >= MAX_ROCKETS) return;
//     for (int i = 0; i < MAX_ROCKETS; ++i) {
//         if (!rockets_[i].active) {
//             rockets_[i].active = true;
//             rockets_[i].exploding = false;
//             rockets_[i].explodeTimer = 0.f;
//             rockets_[i].frameIndex = 0;
//             rockets_[i].animTimer = 0.f;
//             rockets_[i].x = startX;
//             rockets_[i].y = startY;
//             rockets_[i].velocityX = vX;
//             rockets_[i].velocityY = vY;
//             ++rocketCount_;
//             break;
//         }
//     }
// }

// void Gamakichi::fireVolley(World& world) {
//     if (world.playerCount() == 0) return;

//     Player* player = world.player(0);
//     Vec2 playerPos = player->position();
//     float leftX = pos_.x + 10.f;
//     float leftY = pos_.y + 60.f;
//     float rightX = pos_.x + 130.f;
//     float rightY = pos_.y + 60.f;
//     float centerX = pos_.x + 75.f;
//     float centerY = pos_.y + 10.f;

//     if (hp_ > 34) {
//         float angleL = std::atan2(playerPos.y - leftY, playerPos.x - leftX);
//         spawnRocket(leftX, leftY, std::cos(angleL) * 250.f, std::sin(angleL) * 250.f);

//         float offsetX = playerPos.x + (std::rand() % 61 - 30);
//         float offsetY = playerPos.y + (std::rand() % 61 - 30);
//         float angleR = std::atan2(offsetY - rightY, offsetX - rightX);
//         spawnRocket(rightX, rightY, std::cos(angleR) * 250.f, std::sin(angleR) * 250.f);
//     } else if (hp_ > 15) {
//         float angleL = std::atan2(playerPos.y - leftY, playerPos.x - leftX);
//         spawnRocket(leftX, leftY, std::cos(angleL) * 250.f, std::sin(angleL) * 250.f);

//         float angleR = std::atan2(playerPos.y - rightY, playerPos.x - rightX);
//         spawnRocket(rightX, rightY, std::cos(angleR) * 250.f, std::sin(angleR) * 250.f);

//         spawnRocket(centerX, centerY, 30.f, -300.f);
//     } else {
//         float angles[] = { -150.f, -120.f, -60.f, -30.f };
//         for (int i = 0; i < 4; ++i) {
//             float rad = angles[i] * M_PI / 180.f;
//             spawnRocket(centerX, centerY, std::cos(rad) * 300.f, std::sin(rad) * 300.f);
//         }
//     }
// }

// void Gamakichi::updateRockets(float dt, World& world) {
//     for (int i = 0; i < MAX_ROCKETS; ++i) {
//         if (!rockets_[i].active) continue;

//         if (!rockets_[i].exploding) {
//             rockets_[i].velocityY += 200.f * dt;
//             rockets_[i].x += rockets_[i].velocityX * dt;
//             rockets_[i].y += rockets_[i].velocityY * dt;

//             if (rockets_[i].x < -50.f || rockets_[i].x > constants::PLAY_W + 50.f ||
//                 rockets_[i].y < -50.f || rockets_[i].y > constants::PLAY_H + 50.f) {
//                 rockets_[i].active = false;
//                 --rocketCount_;
//                 continue;
//             }

//             HitBox rocketBox(rockets_[i].x, rockets_[i].y, 12.f, 8.f);
//             bool hit = false;
//             for (std::size_t j = 0; j < world.platformCount(); ++j) {
//                 if (rocketBox.intersects(world.platform(j)->hitbox())) {
//                     hit = true;
//                     break;
//                 }
//             }

//             for (std::size_t p = 0; p < world.playerCount(); ++p) {
//                 Player* player = world.player(p);
//                 if (!player->alive() || player->isInvulnerable()) continue;
//                 if (rocketBox.intersects(player->hitbox())) {
//                     player->takeDamage();
//                     hit = true;
//                     break;
//                 }
//             }

//             if (hit) {
//                 rockets_[i].exploding = true;
//                 rockets_[i].explodeTimer = 0.f;
//                 rockets_[i].velocityX = 0.f;
//                 rockets_[i].velocityY = 0.f;
//                 HitBox blast(rockets_[i].x - 30.f, rockets_[i].y - 30.f, 60.f, 60.f);
//                 for (std::size_t p = 0; p < world.playerCount(); ++p) {
//                     Player* player = world.player(p);
//                     if (!player->alive() || player->isInvulnerable()) continue;
//                     if (blast.intersects(player->hitbox())) {
//                         player->takeDamage();
//                     }
//                 }
//             }
//         } else {
//             rockets_[i].explodeTimer += dt;
//             if (rockets_[i].explodeTimer >= 0.5f) {
//                 rockets_[i].active = false;
//                 --rocketCount_;
//             }
//         }
//     }
// }

// void Gamakichi::draw(sf::RenderWindow& window,
//                      bool debugHitboxes,
//                      bool debugFull) const {
//     drawSprite(window);
//     drawHealthBar(window);

//     for (int i = 0; i < MAX_ROCKETS; ++i) {
//         if (!rockets_[i].active) continue;
//         if (rockets_[i].exploding) {
//             sf::CircleShape blast(30.f);
//             blast.setOrigin({ 30.f, 30.f });
//             blast.setPosition({ rockets_[i].x, rockets_[i].y });
//             blast.setFillColor(sf::Color(255, 120, 0, 180));
//             window.draw(blast);
//         } else {
//             sf::RectangleShape rocket({ 12.f, 8.f });
//             rocket.setOrigin({ 6.f, 4.f });
//             rocket.setPosition({ rockets_[i].x, rockets_[i].y });
//             rocket.setRotation(std::atan2(rockets_[i].velocityY, rockets_[i].velocityX) * 180.f / M_PI);
//             rocket.setFillColor(sf::Color::White);
//             window.draw(rocket);
//         }
//     }

//     if (debugHitboxes || debugFull) drawHitBox(window, hitbox(), sf::Color::Red);
// }

// void Gamakichi::drawHealthBar(sf::RenderWindow& window) const {
//     float barWidth = 250.f;
//     float barHeight = 18.f;
//     float x = constants::WINDOW_W / 2.f - barWidth / 2.f;
//     float y = 20.f;

//     sf::RectangleShape bg({ barWidth, barHeight });
//     bg.setPosition({ x, y });
//     bg.setFillColor(sf::Color(50, 50, 50));
//     window.draw(bg);

//     sf::Color fillColor = (hp_ <= 15) ? sf::Color(150, 0, 255) : (hp_ <= 34 ? sf::Color::Red : sf::Color(255, 165, 0));
//     float fill = barWidth * (static_cast<float>(hp_) / 50.f);
//     sf::RectangleShape fg({ fill, barHeight });
//     fg.setPosition({ x, y });
//     fg.setFillColor(fillColor);
//     window.draw(fg);

//     if (healthLabelReady_) {
//         sf::FloatRect bounds = healthLabel_.getLocalBounds();
//         healthLabel_.setPosition({ x + barWidth / 2.f - bounds.width / 2.f,
//                                    y - bounds.height - 4.f });
//         window.draw(healthLabel_);
//     }
// }

#include "Gamakichi.h"
#include <cstdlib>   // rand()
#include <cmath>     // cos, sin, atan2, fabsf

static constexpr float PI = 3.14159265358979323846f;

// ─────────────────────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────────────────────
Gamakichi::Gamakichi(float screenWidth, float screenHeight)
    : mX(screenWidth * 0.5f - 80.0f)            // Horizontally centred
    , mY(screenHeight + 80.0f)                  // Fully below screen
    , mCombatY(screenHeight - 300.0f)           // Target combat position
    , mDriftDirection(1.0f)
    , mScreenWidth(screenWidth)
    , mScreenHeight(screenHeight)
    , mPhase(Phase::ENTERING)
    , mAlive(true)
    , mDeathComplete(false)
    , mCurrentHP(MAX_HP)
    , mAttackTimer(0.0f)
    , mAttackInterval(3.0f)
    , mChildSpawnTimer(0.0f)
    , mChildSpawnInterval(6.0f)
    , mAnimTimer(0.0f)
    , mFrameIndex(0)
    , mDeathAnimTimer(0.0f)
    , mDeathFrameIndex(0)
    , mHurt(false)
    , mHurtTimer(0.0f)
    , mRocketCount(0)
    , mActiveChildCount(0)
    , mPlatformCount(0)
    , mPlayerX(screenWidth * 0.5f)
    , mPlayerY(screenHeight * 0.5f)
    , mTexIdle(nullptr)
    , mTexEnraged(nullptr)
    , mTexDeath(nullptr)
    , mTexRocket(nullptr)
    , mTexExplosion(nullptr)
    , mTexChild(nullptr)
    , mTexChildEncased(nullptr)
    , mFontLoaded(false)
{
    // Initialise rockets
    for (int i = 0; i < MAX_ROCKETS; ++i)
    {
        mRockets[i].active       = false;
        mRockets[i].exploding    = false;
        mRockets[i].x            = 0.0f;
        mRockets[i].y            = 0.0f;
        mRockets[i].velocityX    = 0.0f;
        mRockets[i].velocityY    = 0.0f;
        mRockets[i].explodeTimer = 0.0f;
        mRockets[i].frameIndex   = 0;
        mRockets[i].animTimer    = 0.0f;
    }

    // Initialise children
    for (int i = 0; i < MAX_CHILDREN; ++i)
    {
        mChildren[i].active           = false;
        mChildren[i].x                = 0.0f;
        mChildren[i].y                = 0.0f;
        mChildren[i].velocityX        = 0.0f;
        mChildren[i].velocityY        = 0.0f;
        mChildren[i].facingRight      = true;
        mChildren[i].onGround         = false;
        mChildren[i].encased          = false;
        mChildren[i].encaseShakeTimer = 0.0f;
        mChildren[i].animTimer        = 0.0f;
        mChildren[i].frameIndex       = 0;
        mChildren[i].health           = 1;
    }

    // Initialise platform arrays
    for (int i = 0; i < MAX_PLATFORMS; ++i)
    {
        mPlatformTopY[i]  = 0.0f;
        mPlatformLeftX[i] = 0.0f;
        mPlatformWidth[i] = 0.0f;
    }

    // HP bar
    mHPBarBackground.setSize(sf::Vector2f(250.0f, 18.0f));
    mHPBarBackground.setFillColor(sf::Color(60, 60, 60));
    mHPBarBackground.setPosition(275.0f, 20.0f); // (800/2) - 125

    mHPBarFill.setSize(sf::Vector2f(250.0f, 18.0f));
    mHPBarFill.setFillColor(sf::Color(220, 120, 0)); // Orange for phase 1
    mHPBarFill.setPosition(275.0f, 20.0f);

    mFontLoaded = mFont.loadFromFile("assets/fonts/game.ttf");
    if (mFontLoaded)
    {
        mHPLabel.setFont(mFont);
        mHPLabel.setString("GAMAKICHI");
        mHPLabel.setCharacterSize(14);
        mHPLabel.setFillColor(sf::Color::White);
        mHPLabel.setPosition(355.0f, 4.0f);
    }

    // Debug rect
    mDebugRect.setFillColor(sf::Color::Transparent);
    mDebugRect.setOutlineColor(sf::Color::Red);
    mDebugRect.setOutlineThickness(2.0f);
}

// ─────────────────────────────────────────────────────────────────────────────
// Destructor
// ─────────────────────────────────────────────────────────────────────────────
Gamakichi::~Gamakichi()
{
    // All arrays are stack-allocated — nothing to delete
}

// ─────────────────────────────────────────────────────────────────────────────
// update
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::update(float dt)
{
    if (!mAlive) return;

    // ── Hurt flash timer ──
    if (mHurt)
    {
        mHurtTimer += dt;
        if (mHurtTimer >= HURT_DURATION)
        {
            mHurt      = false;
            mHurtTimer = 0.0f;
        }
    }

    switch (mPhase)
    {
    case Phase::ENTERING:
        updateEntry(dt);
        break;

    case Phase::PHASE1:
    case Phase::PHASE2:
    case Phase::PHASE3:
    {
        // Drift
        updateDrift(dt);

        // Attack: fire rockets
        mAttackTimer += dt;
        if (mAttackTimer >= mAttackInterval)
        {
            mAttackTimer = 0.0f;
            fireVolley();
        }

        // Spawn children
        mChildSpawnTimer += dt;
        if (mChildSpawnTimer >= mChildSpawnInterval)
        {
            mChildSpawnTimer = 0.0f;
            spawnChildren();
        }

        // Update rockets
        updateRockets(dt);

        // Update children
        updateChildren(dt);

        // Body animation
        {
            bool enraged   = (mPhase == Phase::PHASE3);
            float frameDur = enraged ? ENRAGED_FRAME_DUR : IDLE_FRAME_DUR;
            int   frameMax = enraged ? ENRAGED_FRAMES    : IDLE_FRAMES;

            mAnimTimer += dt;
            if (mAnimTimer >= frameDur)
            {
                mAnimTimer  = 0.0f;
                mFrameIndex = (mFrameIndex + 1) % frameMax;
            }
        }

        // Phase check
        checkPhaseTransition();
        break;
    }

    case Phase::DYING:
        updateDeathAnim(dt);
        updateRockets(dt); // Let existing rockets finish
        break;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// draw
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::draw(sf::RenderWindow& window, bool debug)
{
    if (!mAlive && mDeathComplete) return;

    // ── Children (drawn behind boss) ──
    drawChildren(window, debug);

    // ── Rockets and explosions ──
    drawRockets(window, debug);

    // ── Boss body ──
    sf::Texture* tex = nullptr;

    if (mPhase == Phase::DYING)
    {
        tex = mTexDeath;
    }
    else if (mPhase == Phase::PHASE3)
    {
        tex = mTexEnraged ? mTexEnraged : mTexIdle;
    }
    else
    {
        tex = mTexIdle;
    }

    if (tex)
    {
        mSprite.setTexture(*tex);
        mSprite.setTextureRect(sf::IntRect(mFrameIndex * (int)SPRITE_W, 0,
                                           (int)SPRITE_W, (int)SPRITE_H));
        mSprite.setPosition(mX, mY);

        // Hurt flash: tint white
        if (mHurt)
            mSprite.setColor(sf::Color(255, 255, 255, 200));
        else
            mSprite.setColor(sf::Color::White);

        window.draw(mSprite);
    }
    else
    {
        // Fallback coloured rectangle
        sf::RectangleShape fallback(sf::Vector2f(SPRITE_W, SPRITE_H));
        sf::Color col = (mPhase == Phase::PHASE3) ? sf::Color(180, 0, 180) : sf::Color(0, 160, 80);
        fallback.setFillColor(col);
        fallback.setPosition(mX, mY);
        window.draw(fallback);
    }

    // ── Health bar (not during entry or death) ──
    if (mPhase != Phase::ENTERING && mPhase != Phase::DYING)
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
sf::FloatRect Gamakichi::getHitBox() const
{
    return sf::FloatRect(mX + 20.0f, mY + 20.0f, 120.0f, 120.0f);
}

// ─────────────────────────────────────────────────────────────────────────────
// isAlive
// ─────────────────────────────────────────────────────────────────────────────
bool Gamakichi::isAlive() const
{
    return mAlive;
}

// ─────────────────────────────────────────────────────────────────────────────
// takeDamage
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::takeDamage(int amount)
{
    if (!mAlive || mPhase == Phase::DYING || mPhase == Phase::ENTERING) return;

    mCurrentHP -= amount;
    if (mCurrentHP < 0) mCurrentHP = 0;

    // Trigger hurt flash
    mHurt      = true;
    mHurtTimer = 0.0f;

    checkPhaseTransition();

    if (mCurrentHP <= 0)
    {
        mPhase         = Phase::DYING;
        mDeathAnimTimer= 0.0f;
        mDeathFrameIndex = 0;
        mAnimTimer     = 0.0f;
        mFrameIndex    = 0;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// getGemDrop / getScoreDrop
// ─────────────────────────────────────────────────────────────────────────────
int Gamakichi::getGemDrop()   const { return 500; }
int Gamakichi::getScoreDrop() const { return 10000; }

// ─────────────────────────────────────────────────────────────────────────────
// isEncaseable
// ─────────────────────────────────────────────────────────────────────────────
bool Gamakichi::isEncaseable() const { return false; }

// ─────────────────────────────────────────────────────────────────────────────
// setPlatforms
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::setPlatforms(float* ys, float* xs, float* widths, int count)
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
// setPlayerPosition
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::setPlayerPosition(float px, float py)
{
    mPlayerX = px;
    mPlayerY = py;
}

// ─────────────────────────────────────────────────────────────────────────────
// isInExplosionRadius
// ─────────────────────────────────────────────────────────────────────────────
bool Gamakichi::isInExplosionRadius(sf::FloatRect rect) const
{
    for (int i = 0; i < MAX_ROCKETS; ++i)
    {
        if (!mRockets[i].active || !mRockets[i].exploding) continue;

        sf::FloatRect blastZone(
            mRockets[i].x - EXPLOSION_RADIUS,
            mRockets[i].y - EXPLOSION_RADIUS,
            EXPLOSION_RADIUS * 2.0f,
            EXPLOSION_RADIUS * 2.0f
        );

        if (blastZone.intersects(rect))
            return true;
    }
    return false;
}

// ─────────────────────────────────────────────────────────────────────────────
// checkChildCollision
// ─────────────────────────────────────────────────────────────────────────────
int Gamakichi::checkChildCollision(sf::FloatRect rect)
{
    for (int i = 0; i < MAX_CHILDREN; ++i)
    {
        if (!mChildren[i].active || mChildren[i].encased) continue;

        sf::FloatRect childRect(mChildren[i].x, mChildren[i].y, CHILD_W, CHILD_H);
        if (childRect.intersects(rect))
            return i;
    }
    return -1;
}

// ─────────────────────────────────────────────────────────────────────────────
// damageChild
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::damageChild(int index)
{
    if (index < 0 || index >= MAX_CHILDREN) return;
    if (!mChildren[index].active)           return;

    mChildren[index].health -= 1;
    if (mChildren[index].health <= 0)
    {
        mChildren[index].encased          = true;
        mChildren[index].velocityX        = 0.0f;
        mChildren[index].encaseShakeTimer = 0.0f;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// isDeathComplete / getX / getY / getPhase
// ─────────────────────────────────────────────────────────────────────────────
bool           Gamakichi::isDeathComplete() const { return mDeathComplete; }
float          Gamakichi::getX()            const { return mX; }
float          Gamakichi::getY()            const { return mY; }
Gamakichi::Phase Gamakichi::getPhase()      const { return mPhase; }

// ─────────────────────────────────────────────────────────────────────────────
// Texture setters
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::setIdleTexture(sf::Texture& t)        { mTexIdle         = &t; }
void Gamakichi::setEnragedTexture(sf::Texture& t)     { mTexEnraged      = &t; }
void Gamakichi::setDeathTexture(sf::Texture& t)       { mTexDeath        = &t; }
void Gamakichi::setRocketTexture(sf::Texture& t)      { mTexRocket       = &t; }
void Gamakichi::setExplosionTexture(sf::Texture& t)   { mTexExplosion    = &t; }
void Gamakichi::setChildTexture(sf::Texture& t)       { mTexChild        = &t; }
void Gamakichi::setChildEncasedTexture(sf::Texture& t){ mTexChildEncased = &t; }
// ═════════════════════════════════════════════════════════════════════════════
// PRIVATE HELPERS  (appended to Gamakichi.cpp)
// ═════════════════════════════════════════════════════════════════════════════

// NOTE: This file is meant to be compiled together with Gamakichi.cpp.
// Split into a second .cpp to keep file sizes manageable.
// Both files #include "Gamakichi.h"; the linker will merge them.

#include "Gamakichi.h"
#include <cstdlib>
#include <cmath>

static constexpr float PI2 = 3.14159265358979323846f;

// ─────────────────────────────────────────────────────────────────────────────
// updateEntry
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::updateEntry(float dt)
{
    // Move upward
    mY -= ENTRY_SPEED * dt;

    // Reached combat position?
    if (mY <= mCombatY)
    {
        mY     = mCombatY;
        mPhase = Phase::PHASE1;

        // Set initial attack parameters for Phase 1
        mAttackInterval      = 3.0f;
        mChildSpawnInterval  = 6.0f;
        mAttackTimer         = 0.0f;
        mChildSpawnTimer     = 0.0f;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// updateDrift
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::updateDrift(float dt)
{
    float speed = (mPhase == Phase::PHASE3) ? DRIFT_SPEED_P3 : DRIFT_SPEED_P1;

    mX += mDriftDirection * speed * dt;

    if (mX < DRIFT_LEFT_BOUND)
    {
        mX              = DRIFT_LEFT_BOUND;
        mDriftDirection = 1.0f;
    }
    else if (mX + SPRITE_W > driftRightBound())
    {
        mX              = driftRightBound() - SPRITE_W;
        mDriftDirection = -1.0f;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// driftRightBound
// ─────────────────────────────────────────────────────────────────────────────
float Gamakichi::driftRightBound() const
{
    return mScreenWidth - 50.0f;
}

// ─────────────────────────────────────────────────────────────────────────────
// fireVolley
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::fireVolley()
{
    // Launch positions relative to Gamakichi body
    float leftArmX   = mX + 10.0f;
    float leftArmY   = mY + 60.0f;
    float rightArmX  = mX + 130.0f;
    float rightArmY  = mY + 60.0f;
    float centreTopX = mX + 75.0f;
    float centreTopY = mY + 10.0f;

    float spd = (mPhase == Phase::PHASE3) ? ROCKET_SPEED_P3 : ROCKET_SPEED;

    // Small random offset applied to target for right-arm shot
    float offX = (float)((rand() % 61) - 30); // [-30, +30]
    float offY = (float)((rand() % 61) - 30);

    switch (mPhase)
    {
    case Phase::PHASE1:
        // 2 rockets: left arm → player, right arm → player + offset
        fireRocket(leftArmX,  leftArmY,  mPlayerX,        mPlayerY,        spd);
        fireRocket(rightArmX, rightArmY, mPlayerX + offX, mPlayerY + offY, spd);
        break;

    case Phase::PHASE2:
        // 3 rockets: left arm → player, right arm → player + offset,
        //            centre top → straight up with slight right bias
        fireRocket(leftArmX,  leftArmY,  mPlayerX,        mPlayerY,        spd);
        fireRocket(rightArmX, rightArmY, mPlayerX + offX, mPlayerY + offY, spd);
        // Centre top fires at a fixed angle: slightly upward-right (-75 degrees)
        fireRocketAngle(centreTopX, centreTopY, -75.0f, spd);
        break;

    case Phase::PHASE3:
        // 4 rockets in spread fan: angles -150, -120, -60, -30 degrees
        fireRocketAngle(leftArmX,   leftArmY,  -150.0f, spd);
        fireRocketAngle(leftArmX,   leftArmY,  -120.0f, spd);
        fireRocketAngle(rightArmX,  rightArmY,  -60.0f, spd);
        fireRocketAngle(rightArmX,  rightArmY,  -30.0f, spd);
        break;

    default:
        break;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// fireRocket  (aim toward a world-space target)
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::fireRocket(float oX, float oY, float tX, float tY, float speed)
{
    if (mRocketCount >= MAX_ROCKETS) return;

    // Find a free slot
    for (int i = 0; i < MAX_ROCKETS; ++i)
    {
        if (!mRockets[i].active)
        {
            float angle     = atan2f(tY - oY, tX - oX);
            mRockets[i].x          = oX;
            mRockets[i].y          = oY;
            mRockets[i].velocityX  = cosf(angle) * speed;
            mRockets[i].velocityY  = sinf(angle) * speed;
            mRockets[i].active     = true;
            mRockets[i].exploding  = false;
            mRockets[i].explodeTimer = 0.0f;
            mRockets[i].frameIndex = 0;
            mRockets[i].animTimer  = 0.0f;
            ++mRocketCount;
            return;
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// fireRocketAngle  (fire at a fixed angle in degrees)
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::fireRocketAngle(float oX, float oY, float angleDeg, float speed)
{
    if (mRocketCount >= MAX_ROCKETS) return;

    float angleRad = angleDeg * (PI2 / 180.0f);

    for (int i = 0; i < MAX_ROCKETS; ++i)
    {
        if (!mRockets[i].active)
        {
            mRockets[i].x          = oX;
            mRockets[i].y          = oY;
            mRockets[i].velocityX  = cosf(angleRad) * speed;
            mRockets[i].velocityY  = sinf(angleRad) * speed;
            mRockets[i].active     = true;
            mRockets[i].exploding  = false;
            mRockets[i].explodeTimer = 0.0f;
            mRockets[i].frameIndex = 0;
            mRockets[i].animTimer  = 0.0f;
            ++mRocketCount;
            return;
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// updateRockets
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::updateRockets(float dt)
{
    for (int i = 0; i < MAX_ROCKETS; ++i)
    {
        if (!mRockets[i].active) continue;

        GamakichiRocket& r = mRockets[i];

        if (r.exploding)
        {
            // Advance explosion animation
            r.animTimer += dt;
            if (r.animTimer >= EXPLODE_FRAME_DUR)
            {
                r.animTimer = 0.0f;
                ++r.frameIndex;
            }

            r.explodeTimer += dt;
            if (r.explodeTimer >= EXPLODE_DURATION)
            {
                // Done exploding
                r.active = false;
                --mRocketCount;
            }
            continue; // No movement while exploding
        }

        // ── Rocket movement ──
        r.velocityY += ROCKET_GRAVITY * dt; // Light arc gravity
        r.x         += r.velocityX * dt;
        r.y         += r.velocityY * dt;

        // ── Off-screen check (deactivate, no explosion) ──
        bool offScreen =
            (r.x < -ROCKET_W * 2.0f)           ||
            (r.x > mScreenWidth  + ROCKET_W * 2.0f) ||
            (r.y < -ROCKET_H * 2.0f)           ||
            (r.y > mScreenHeight + ROCKET_H * 2.0f);

        if (offScreen)
        {
            r.active = false;
            --mRocketCount;
            continue;
        }

        // ── Platform collision ──
        if (rocketHitsPlatform(r))
        {
            r.exploding    = true;
            r.explodeTimer = 0.0f;
            r.frameIndex   = 0;
            r.animTimer    = 0.0f;
            // Freeze at impact position
            r.velocityX = 0.0f;
            r.velocityY = 0.0f;
        }

        // ── Advance rocket fly animation (if texture is a strip) ──
        r.animTimer += dt;
        if (r.animTimer >= 0.1f) // Rotate visuals every 0.1s
        {
            r.animTimer = 0.0f;
            // frameIndex used for rotation visual — keep at 0 for static sprite
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// rocketHitsPlatform
// ─────────────────────────────────────────────────────────────────────────────
bool Gamakichi::rocketHitsPlatform(const GamakichiRocket& r) const
{
    // Ground floor
    if (r.y + ROCKET_H >= GROUND_Y)
        return true;

    for (int i = 0; i < mPlatformCount; ++i)
    {
        float pLeft  = mPlatformLeftX[i];
        float pRight = pLeft + mPlatformWidth[i];
        float pTop   = mPlatformTopY[i];
        float pBot   = pTop + 12.0f; // Assume platforms are ~12px thick

        // AABB check between rocket centre point and platform rect
        bool xOver = (r.x >= pLeft - ROCKET_W) && (r.x <= pRight + ROCKET_W);
        bool yOver = (r.y >= pTop - ROCKET_H)  && (r.y <= pBot   + ROCKET_H);

        if (xOver && yOver)
            return true;
    }
    return false;
}

// ─────────────────────────────────────────────────────────────────────────────
// spawnChildren
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::spawnChildren()
{
    int toSpawn = 0;
    switch (mPhase)
    {
    case Phase::PHASE1: toSpawn = 1; break;
    case Phase::PHASE2: toSpawn = 2; break;
    case Phase::PHASE3: toSpawn = 3; break;
    default:            toSpawn = 0; break;
    }

    // Left and right spawn positions
    float spawnXLeft  = mX - 20.0f;
    float spawnXRight = mX + SPRITE_W;
    float spawnY      = mY + 80.0f;
    float spawnXTop   = mX + SPRITE_W * 0.5f - CHILD_W * 0.5f; // Top-centre for 3rd

    for (int n = 0; n < toSpawn; ++n)
    {
        if (mActiveChildCount >= MAX_CHILDREN) break;

        // Find a free slot
        int slot = -1;
        for (int i = 0; i < MAX_CHILDREN; ++i)
        {
            if (!mChildren[i].active)
            {
                slot = i;
                break;
            }
        }
        if (slot == -1) break;

        GamakichiChild& c = mChildren[slot];
        c.health           = 1;
        c.encased          = false;
        c.encaseShakeTimer = 0.0f;
        c.velocityY        = 0.0f;
        c.onGround         = false;
        c.animTimer        = 0.0f;
        c.frameIndex       = 0;
        c.active           = true;

        if (n == 0)
        {
            // Left side, moves right
            c.x           = spawnXLeft;
            c.y           = spawnY;
            c.facingRight = true;
            c.velocityX   = CHILD_SPEED;
        }
        else if (n == 1)
        {
            // Right side, moves left
            c.x           = spawnXRight;
            c.y           = spawnY;
            c.facingRight = false;
            c.velocityX   = -CHILD_SPEED;
        }
        else
        {
            // Third child drops from top-centre
            c.x           = spawnXTop;
            c.y           = mY;        // Starts at Gamakichi's top
            c.facingRight = (rand() % 2 == 0);
            c.velocityX   = c.facingRight ? CHILD_SPEED : -CHILD_SPEED;
        }

        ++mActiveChildCount;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// updateChildren
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::updateChildren(float dt)
{
    for (int i = 0; i < MAX_CHILDREN; ++i)
    {
        if (!mChildren[i].active) continue;

        GamakichiChild& c = mChildren[i];

        if (c.encased)
        {
            // Count up toward shake-free
            c.encaseShakeTimer += dt;
            if (c.encaseShakeTimer >= CHILD_SHAKE_DURATION)
            {
                // Shakes free
                c.encased          = false;
                c.health           = 1;
                c.encaseShakeTimer = 0.0f;
                c.velocityX        = c.facingRight ? CHILD_SPEED : -CHILD_SPEED;
            }
            continue;
        }

        // ── Horizontal movement ──
        c.x += c.velocityX * dt;

        // Screen-edge bounce
        if (c.x < 0.0f)
        {
            c.x           = 0.0f;
            c.velocityX   = CHILD_SPEED;
            c.facingRight = true;
        }
        else if (c.x + CHILD_W > mScreenWidth)
        {
            c.x           = mScreenWidth - CHILD_W;
            c.velocityX   = -CHILD_SPEED;
            c.facingRight = false;
        }

        // ── Gravity + landing ──
        applyChildGravity(c, dt);

        // ── Walk animation ──
        c.animTimer += dt;
        if (c.animTimer >= CHILD_FRAME_DUR)
        {
            c.animTimer  = 0.0f;
            c.frameIndex = (c.frameIndex + 1) % CHILD_WALK_FRAMES;
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// applyChildGravity
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::applyChildGravity(GamakichiChild& c, float dt)
{
    c.onGround  = false;
    c.velocityY += CHILD_GRAVITY * dt;
    c.y         += c.velocityY * dt;

    float childBottom = c.y + CHILD_H;

    // Check platforms
    for (int i = 0; i < mPlatformCount; ++i)
    {
        float pLeft  = mPlatformLeftX[i];
        float pRight = pLeft + mPlatformWidth[i];
        float pTop   = mPlatformTopY[i];

        bool overPlat = (c.x + CHILD_W > pLeft) && (c.x < pRight);

        if (overPlat && c.velocityY > 0.0f &&
            childBottom >= pTop && childBottom <= pTop + 20.0f)
        {
            c.y         = pTop - CHILD_H;
            c.velocityY = 0.0f;
            c.onGround  = true;
        }
    }

    // Ground floor
    if (c.y + CHILD_H >= GROUND_Y)
    {
        c.y         = GROUND_Y - CHILD_H;
        c.velocityY = 0.0f;
        c.onGround  = true;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// drawRockets
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::drawRockets(sf::RenderWindow& window, bool debug)
{
    for (int i = 0; i < MAX_ROCKETS; ++i)
    {
        if (!mRockets[i].active) continue;

        const GamakichiRocket& r = mRockets[i];

        if (r.exploding)
        {
            // Draw explosion frame
            if (mTexExplosion)
            {
                int fw = (int)(EXPLOSION_RADIUS * 2.0f);
                mExplosionSprite.setTexture(*mTexExplosion);
                mExplosionSprite.setTextureRect(sf::IntRect(r.frameIndex * fw, 0, fw, fw));
                mExplosionSprite.setOrigin(EXPLOSION_RADIUS, EXPLOSION_RADIUS);
                mExplosionSprite.setPosition(r.x, r.y);
                window.draw(mExplosionSprite);
            }
            else
            {
                // Fallback: orange circle via rectangle
                sf::RectangleShape exp(sf::Vector2f(EXPLOSION_RADIUS * 2.0f, EXPLOSION_RADIUS * 2.0f));
                exp.setFillColor(sf::Color(255, 140, 0, 180));
                exp.setOrigin(EXPLOSION_RADIUS, EXPLOSION_RADIUS);
                exp.setPosition(r.x, r.y);
                window.draw(exp);
            }

            // Debug blast radius
            if (debug)
            {
                sf::RectangleShape blastDbg(sf::Vector2f(EXPLOSION_RADIUS * 2.0f, EXPLOSION_RADIUS * 2.0f));
                blastDbg.setFillColor(sf::Color::Transparent);
                blastDbg.setOutlineColor(sf::Color(255, 165, 0));
                blastDbg.setOutlineThickness(1.0f);
                blastDbg.setOrigin(EXPLOSION_RADIUS, EXPLOSION_RADIUS);
                blastDbg.setPosition(r.x, r.y);
                window.draw(blastDbg);
            }
        }
        else
        {
            // Draw flying rocket — rotate to face direction of travel
            if (mTexRocket)
            {
                mRocketSprite.setTexture(*mTexRocket);
                mRocketSprite.setTextureRect(sf::IntRect(0, 0, (int)ROCKET_W, (int)ROCKET_H));
                mRocketSprite.setOrigin(ROCKET_W * 0.5f, ROCKET_H * 0.5f);

                // Rotate to face velocity direction
                float angle = atan2f(r.velocityY, r.velocityX) * (180.0f / PI2);
                mRocketSprite.setRotation(angle);
                mRocketSprite.setPosition(r.x, r.y);
                window.draw(mRocketSprite);
            }
            else
            {
                // Fallback: small red rectangle
                sf::RectangleShape fallback(sf::Vector2f(ROCKET_W, ROCKET_H));
                fallback.setFillColor(sf::Color(220, 50, 50));
                fallback.setOrigin(ROCKET_W * 0.5f, ROCKET_H * 0.5f);
                fallback.setPosition(r.x, r.y);
                window.draw(fallback);
            }

            // Debug hitbox for rocket (yellow)
            if (debug)
            {
                sf::RectangleShape rDbg(sf::Vector2f(ROCKET_W, ROCKET_H));
                rDbg.setFillColor(sf::Color::Transparent);
                rDbg.setOutlineColor(sf::Color::Yellow);
                rDbg.setOutlineThickness(1.0f);
                rDbg.setOrigin(ROCKET_W * 0.5f, ROCKET_H * 0.5f);
                rDbg.setPosition(r.x, r.y);
                window.draw(rDbg);
            }
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// drawChildren
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::drawChildren(sf::RenderWindow& window, bool debug)
{
    for (int i = 0; i < MAX_CHILDREN; ++i)
    {
        if (!mChildren[i].active) continue;

        const GamakichiChild& c = mChildren[i];
        sf::Texture* tex = c.encased ? mTexChildEncased : mTexChild;

        if (tex)
        {
            mChildSprite.setTexture(*tex);

            if (!c.encased)
            {
                mChildSprite.setTextureRect(sf::IntRect(
                    c.frameIndex * (int)CHILD_W, 0,
                    (int)CHILD_W, (int)CHILD_H
                ));
            }
            else
            {
                mChildSprite.setTextureRect(sf::IntRect(0, 0, (int)CHILD_W, (int)CHILD_H));
            }

            // Flip for facing direction
            if (!c.facingRight)
            {
                mChildSprite.setScale(-1.0f, 1.0f);
                mChildSprite.setPosition(c.x + CHILD_W, c.y);
            }
            else
            {
                mChildSprite.setScale(1.0f, 1.0f);
                mChildSprite.setPosition(c.x, c.y);
            }

            window.draw(mChildSprite);
        }
        else
        {
            sf::RectangleShape fallback(sf::Vector2f(CHILD_W, CHILD_H));
            fallback.setFillColor(c.encased ? sf::Color(200, 220, 255) : sf::Color(0, 180, 100));
            fallback.setPosition(c.x, c.y);
            window.draw(fallback);
        }

        // Debug hitbox (red)
        if (debug)
        {
            sf::RectangleShape cDbg(sf::Vector2f(CHILD_W, CHILD_H));
            cDbg.setFillColor(sf::Color::Transparent);
            cDbg.setOutlineColor(sf::Color::Red);
            cDbg.setOutlineThickness(1.0f);
            cDbg.setPosition(c.x, c.y);
            window.draw(cDbg);
        }
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// drawHealthBar
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::drawHealthBar(sf::RenderWindow& window)
{
    window.draw(mHPBarBackground);

    float fillW = 250.0f * (static_cast<float>(mCurrentHP) / static_cast<float>(MAX_HP));
    if (fillW < 0.0f) fillW = 0.0f;

    // Colour shifts by phase
    sf::Color fillCol;
    switch (mPhase)
    {
    case Phase::PHASE1: fillCol = sf::Color(220, 120,   0); break; // Orange
    case Phase::PHASE2: fillCol = sf::Color(200,  30,  30); break; // Red
    case Phase::PHASE3: fillCol = sf::Color(140,   0, 200); break; // Purple
    default:            fillCol = sf::Color(200,  30,  30); break;
    }

    mHPBarFill.setFillColor(fillCol);
    mHPBarFill.setSize(sf::Vector2f(fillW, 18.0f));
    window.draw(mHPBarFill);

    if (mFontLoaded)
        window.draw(mHPLabel);
}

// ─────────────────────────────────────────────────────────────────────────────
// updateDeathAnim
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::updateDeathAnim(float dt)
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
            return;
        }
    }
    mFrameIndex = mDeathFrameIndex;
}

// ─────────────────────────────────────────────────────────────────────────────
// checkPhaseTransition
// ─────────────────────────────────────────────────────────────────────────────
void Gamakichi::checkPhaseTransition()
{
    if (mPhase == Phase::PHASE1 && mCurrentHP <= 34)
    {
        mPhase              = Phase::PHASE2;
        mAttackInterval     = 2.2f;
        mChildSpawnInterval = 4.0f;
        mAttackTimer        = 0.0f;
        mChildSpawnTimer    = 0.0f;
        mAnimTimer          = 0.0f;
        mFrameIndex         = 0;
    }
    else if (mPhase == Phase::PHASE2 && mCurrentHP <= 15)
    {
        mPhase              = Phase::PHASE3;
        mAttackInterval     = 1.5f;
        mChildSpawnInterval = 2.5f;
        mAttackTimer        = 0.0f;
        mChildSpawnTimer    = 0.0f;
        mAnimTimer          = 0.0f;
        mFrameIndex         = 0;
    }
}