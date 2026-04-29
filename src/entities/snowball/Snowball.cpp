#include "Snowball.h"

#include <SFML/Graphics/CircleShape.hpp>
#include "SnowballStates.h"
#include "../../core/Constants.h"
#include "../../levels/World.h"

Snowball::Snowball(Vec2 spawn, bool facingRight, float distanceBudget)
    : facingRight_(facingRight), distanceBudget_(distanceBudget) {
    pos_ = spawn;
    vel_ = { facingRight ? constants::SNOWBALL_SPEED : -constants::SNOWBALL_SPEED, 0.f };
    state_ = new FlyingState();
    state_->onEnter(*this);
}

Snowball::~Snowball() {
    delete state_;
}

void Snowball::update(float dt, World& world) {
    if (state_) state_->update(*this, dt, world);
}

void Snowball::setState(SnowballState* next, World&) {
    delete state_;
    state_ = next;
    if (state_) state_->onEnter(*this);
}

void Snowball::draw(sf::RenderWindow& window, bool debugHitboxes, bool debugFull) const {
    sf::CircleShape c(radius_);
    c.setPosition({ pos_.x, pos_.y });
    c.setFillColor(sf::Color(240, 250, 255));
    c.setOutlineColor(sf::Color(120, 150, 200));
    c.setOutlineThickness(1.5f);
    window.draw(c);
    if (debugHitboxes || debugFull) drawHitBox(window, hitbox(), sf::Color::Yellow);
}

HitBox Snowball::hitbox() const {
    float d = radius_ * 2.f;
    return { pos_.x, pos_.y, d, d };
}

void Snowball::kick(bool toRight) {
    facingRight_ = toRight;
    vel_.x = toRight ? constants::SNOWBALL_ROLL_SPEED : -constants::SNOWBALL_ROLL_SPEED;
}

bool Snowball::isFlying()   const { return state_ && std::string(state_->name()) == "Flying"; }
bool Snowball::isEncasing() const { return state_ && std::string(state_->name()) == "Encasing"; }
bool Snowball::isResting()  const { return state_ && std::string(state_->name()) == "EncasedResting"; }
bool Snowball::isRolling()  const { return state_ && std::string(state_->name()) == "Rolling"; }
bool Snowball::isEncased()  const { return isResting() || isRolling(); }
