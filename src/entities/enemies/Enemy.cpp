#include "Enemy.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <cmath>
#include <cstring>
#include "../../core/Constants.h"
#include "../../core/GameApp.h"
#include "../../core/AssetManager.h"
#include "../../levels/World.h"
#include "../../util/Rng.h"
#include "../../util/SpriteSheet.h"

Enemy::Enemy(ColorVariant variant, int hitsToEncase)
    : variant_(variant), hitsToEncase_(hitsToEncase) {
    auto vs = variantStats(variant);
    speedMul_     = vs.speedMul;
    hitsToEncase_ = hitsToEncase + vs.extraEncaseHits;
}

Enemy::~Enemy() {
    delete sprite_;
}

void Enemy::initSprite(World& world) {
    const char* sheet = sheetName();
    if (!sheet || std::strlen(sheet) == 0) { spriteInit_ = true; return; }

    auto& sheetReg = SpriteSheet::instance();
    if (sheetReg.frameCount(sheet) == 0) { spriteInit_ = true; return; }

    sf::Texture& tex = world.app().assets().getTexture(sheet);
    delete sprite_;
    sprite_ = new sf::Sprite(tex);

    DynArray<sf::IntRect> idle;
    if (sheetReg.hasFrame(sheet, idleFrameIndex())) {
        idle.push(sheetReg.frame(sheet, idleFrameIndex()));
    }

    DynArray<sf::IntRect> walking;
    for (std::size_t i = 0; i < walkFrameCount(); ++i) {
        std::size_t idx = walkStartIndex() + i;
        if (sheetReg.hasFrame(sheet, idx)) {
            walking.push(sheetReg.frame(sheet, idx));
        }
    }
    if (walking.size() == 0 && idle.size() > 0) walking.push(idle[0]);

    DynArray<sf::IntRect> encased;
    if (sheetReg.hasFrame(sheet, encasedFrameIndex())) {
        encased.push(sheetReg.frame(sheet, encasedFrameIndex()));
    } else if (idle.size() > 0) {
        encased.push(idle[0]);
    }

    animator_.addClip("idle",     idle,     1.f,  true);
    animator_.addClip("walking",  walking,  8.f,  true);
    animator_.addClip("encased",  encased,  1.f,  true);
    animator_.addClip("trapped",  walking,  4.f,  true);

    animator_.play("idle");
    spriteInit_ = true;
}

void Enemy::chooseAnimationClip() {
    if (!spriteInit_) return;
    if (encased_)            { animator_.play("encased"); return; }
    if (stunTimer_ > 0.f)    { animator_.play("trapped"); return; }
    if (std::fabs(vel_.x) > 1.f) { animator_.play("walking"); return; }
    animator_.play("idle");
}

void Enemy::update(float dt, World& world) {
    if (!spriteInit_) initSprite(world);
    if (stunTimer_ > 0.f) stunTimer_ -= dt;

    if (encased_) {
        encaseFreeTimer_ -= dt;
        applyGravity(dt);
        world.moveAndCollide(*this, dt);
        if (encaseFreeTimer_ <= 0.f) {
            encased_ = false;
            encaseHits_ = 0;
            stunTimer_ = 0.f;
        }
        chooseAnimationClip();
        animator_.update(dt);
        return;
    }

    if (stunTimer_ > 0.f) {
        applyGravity(dt);
        world.moveAndCollide(*this, dt);
        chooseAnimationClip();
        animator_.update(dt);
        return;
    }

    aiUpdate(dt, world);
    chooseAnimationClip();
    animator_.update(dt);
}

void Enemy::drawSprite(sf::RenderWindow& window) const {
    if (!sprite_) return;
    animator_.apply(*sprite_, !facingRight_);
    sf::IntRect r = sprite_->getTextureRect();
    float fw = static_cast<float>(r.size.x < 0 ? -r.size.x : r.size.x);
    float fh = static_cast<float>(r.size.y);
    if (fw <= 0.f || fh <= 0.f) return;

    HitBox b = hitbox();
    float scale = (b.h + 6.f) / fh;
    sprite_->setScale({ scale, scale });
    float drawW = fw * scale;
    float drawH = fh * scale;
    sprite_->setPosition({
        b.x + b.w * 0.5f - drawW * 0.5f,
        b.y + b.h - drawH + 2.f
    });
    sf::Color tint = encased_ ? sf::Color(220, 240, 255) : sf::Color::White;
    sprite_->setColor(tint);
    window.draw(*sprite_);
}

void Enemy::draw(sf::RenderWindow& window, bool debugHitboxes, bool debugFull) const {
    HitBox b = hitbox();
    if (sprite_) {
        drawSprite(window);
    } else {
        sf::RectangleShape body({ b.w, b.h });
        body.setPosition({ b.x, b.y });
        sf::Color colour;
        switch (variant_) {
            case ColorVariant::Red:    colour = sf::Color(220, 80, 80); break;
            case ColorVariant::Green:  colour = sf::Color(100, 200, 100); break;
            case ColorVariant::Blue:   colour = sf::Color(80, 130, 220); break;
            case ColorVariant::Purple: colour = sf::Color(180, 100, 200); break;
        }
        if (encased_) colour = sf::Color(220, 240, 255);
        body.setFillColor(colour);
        body.setOutlineColor(sf::Color::Black);
        body.setOutlineThickness(1.f);
        window.draw(body);
    }

    if (encaseHits_ > 0 && !encased_) {
        sf::RectangleShape progress({ b.w * encaseHits_ / float(hitsToEncase_), 3.f });
        progress.setPosition({ b.x, b.y - 6.f });
        progress.setFillColor(sf::Color(220, 240, 255));
        window.draw(progress);
    }

    if (debugHitboxes || debugFull) drawHitBox(window, b, sf::Color::Red);
}

HitBox Enemy::hitbox() const {
    return { pos_.x, pos_.y, size_.x, size_.y };
}

bool Enemy::onSnowballHit(World& world) {
    if (encased_) return true;
    encaseHits_ += 1;
    stunTimer_ = 0.25f;
    if (encaseHits_ >= hitsToEncase_) {
        onEncased(world);
        return true;
    }
    return false;
}

void Enemy::onEncased(World&) {
    encased_ = true;
    encaseFreeTimer_ = constants::SNOWBALL_BREAK_FREE_DELAY;
    stunTimer_ = 0.f;
    vel_.x = 0.f;
}

int Enemy::pointValueRandom() const {
    return Rng::intRange(pointLow_, pointHigh_);
}

void Enemy::applyGravity(float dt) {
    vel_.y += constants::GRAVITY * dt;
    if (vel_.y > constants::TERMINAL_VEL_Y) vel_.y = constants::TERMINAL_VEL_Y;
}

void Enemy::faceFromVel() {
    if (vel_.x > 0.f) facingRight_ = true;
    else if (vel_.x < 0.f) facingRight_ = false;
}
