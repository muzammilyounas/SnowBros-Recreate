#include "Player.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <cmath>
#include "../core/Constants.h"
#include "../core/InputManager.h"
#include "../core/GameApp.h"
#include "../core/AssetManager.h"
#include "../levels/World.h"
#include "../util/SpriteSheet.h"

namespace {

const char* sheetForCharacter(int id) {
    switch (id) {
        case 1: return "Player_Green.png";
        case 2: return "Player_Yellow.png";
        case 3: return "Player_Red.png";
        default: return "Player_Blue.png";
    }
}

void pushFrames(DynArray<sf::IntRect>& out, const std::string& sheet,
                std::size_t from, std::size_t count) {
    auto& s = SpriteSheet::instance();
    for (std::size_t i = 0; i < count; ++i) {
        if (s.hasFrame(sheet, from + i)) {
            out.push(s.frame(sheet, from + i));
        }
    }
}

} // namespace

Player::Player(InputBinding binding, int characterId, Vec2 spawn)
    : binding_(binding) {
    pos_ = spawn;
    stats_.characterId = characterId;
}

Player::~Player() {
    delete sprite_;
}

HitBox Player::hitbox() const {
    return { pos_.x, pos_.y, constants::PLAYER_W, constants::PLAYER_H };
}

void Player::initSprite(World& world) {
    const char* sheetName = sheetForCharacter(stats_.characterId);
    sf::Texture& tex = world.app().assets().getTexture(sheetName);
    delete sprite_;
    sprite_ = new sf::Sprite(tex);

    DynArray<sf::IntRect> idle;     pushFrames(idle,    sheetName, 0,  1);
    DynArray<sf::IntRect> walking;  pushFrames(walking, sheetName, 0,  5);
    DynArray<sf::IntRect> jumping;  pushFrames(jumping, sheetName, 7,  1);
    DynArray<sf::IntRect> falling;  pushFrames(falling, sheetName, 8,  1);
    DynArray<sf::IntRect> throwing; pushFrames(throwing,sheetName, 11, 2);
    DynArray<sf::IntRect> dying;    pushFrames(dying,   sheetName, 18, 3);

    if (idle.size()    == 0 && walking.size() > 0) idle.push(walking[0]);
    if (jumping.size() == 0 && walking.size() > 0) jumping.push(walking[0]);
    if (falling.size() == 0 && jumping.size() > 0) falling.push(jumping[0]);
    if (throwing.size()== 0 && idle.size()    > 0) throwing.push(idle[0]);

    animator_.addClip("idle",     idle,     1.f,  true);
    animator_.addClip("walking",  walking,  10.f, true);
    animator_.addClip("jumping",  jumping,  1.f,  false);
    animator_.addClip("falling",  falling,  1.f,  false);
    animator_.addClip("throwing", throwing, 12.f, false);
    animator_.addClip("dying",    dying,    8.f,  false);

    animator_.play("idle");
    spriteInit_ = true;
}

void Player::update(float dt, World& world) {
    if (!spriteInit_) initSprite(world);

    if (invulnTimer_ > 0.f)        invulnTimer_      -= dt;
    if (throwBlinkTimer_ > 0.f)    throwBlinkTimer_  -= dt;
    powerups_.tick(dt, *this);
    launcher_.update(dt);

    const InputManager& input = world.input();
    const float speed = constants::PLAYER_SPEED * stats_.speedMul;

    float ax = 0.f;
    if (input.isHeld(binding_.left))  ax -= 1.f;
    if (input.isHeld(binding_.right)) ax += 1.f;
    vel_.x = ax * speed;
    if (ax > 0.f) facingRight_ = true;
    else if (ax < 0.f) facingRight_ = false;

    if (powerups_.isBalloonActive()) {
        vel_.y = -120.f;
    } else {
        if (onGround_ && input.wasJustPressed(binding_.jump)) {
            vel_.y = constants::JUMP_VEL;
            onGround_ = false;
        }
        vel_.y += constants::GRAVITY * dt;
        if (vel_.y > constants::TERMINAL_VEL_Y) vel_.y = constants::TERMINAL_VEL_Y;
    }

    if (input.wasJustPressed(binding_.throwBall)) {
        launcher_.throwFrom(world, *this);
        throwBlinkTimer_ = 0.25f;
    }

    const char* clip = "idle";
    if      (throwBlinkTimer_ > 0.f) clip = "throwing";
    else if (!onGround_)             clip = (vel_.y < 0.f) ? "jumping" : "falling";
    else if (std::fabs(vel_.x) > 1.f) clip = "walking";
    animator_.play(clip);
    animator_.update(dt);

    world.moveAndCollide(*this, dt);
}

void Player::draw(sf::RenderWindow& window,
                  bool debugHitboxes, bool debugFull) const {
    HitBox box = hitbox();
    if (sprite_) {
        animator_.apply(*sprite_, !facingRight_);
        sf::IntRect r = sprite_->getTextureRect();
        float fw = static_cast<float>(r.size.x < 0 ? -r.size.x : r.size.x);
        float fh = static_cast<float>(r.size.y);
        if (fw > 0.f && fh > 0.f) {
            float scale = (constants::PLAYER_H + 8.f) / fh;
            sprite_->setScale({ scale, scale });
            float drawW = fw * scale;
            float drawH = fh * scale;
            sprite_->setPosition({
                box.x + box.w * 0.5f - drawW * 0.5f,
                box.y + box.h - drawH + 2.f
            });
            sf::Color tint = sf::Color::White;
            if (invulnTimer_ > 0.f && static_cast<int>(invulnTimer_ * 10.f) % 2 == 0) {
                tint = sf::Color(255, 255, 255, 130);
            }
            sprite_->setColor(tint);
            window.draw(*sprite_);
        }
    } else {
        sf::RectangleShape body({ box.w, box.h });
        body.setPosition({ box.x, box.y });
        body.setFillColor(sf::Color(120, 180, 240));
        window.draw(body);
    }

    if (debugHitboxes || debugFull) {
        drawHitBox(window, box, sf::Color::Green);
    }
}

void Player::takeDamage() {
    if (invulnTimer_ > 0.f) return;
    if (stats_.lives > 0) stats_.lives -= 1;
    invulnTimer_ = 1.5f;
}
