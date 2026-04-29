#include "Rocket.h"

#include <SFML/Graphics/CircleShape.hpp>
#include "../../core/Constants.h"
#include "../../levels/World.h"
#include "../Platform.h"

Rocket::Rocket(Vec2 pos, Vec2 dir, float speed) : Projectile(pos, dir, speed) {
    size_ = { 16.f, 10.f };
}

void Rocket::update(float dt, World& world) {
    if (exploding_) {
        explosionTimer_ -= dt;
        if (explosionTimer_ <= 0.f) alive_ = false;
        return;
    }
    pos_ += vel_ * dt;
    if (pos_.x < -50.f || pos_.x > constants::PLAY_W + 50.f
     || pos_.y < -50.f || pos_.y > constants::PLAY_H + 50.f) {
        alive_ = false; return;
    }
    HitBox b = hitbox();
    for (std::size_t i = 0; i < world.platformCount(); ++i) {
        if (b.intersects(world.platform(i)->hitbox())) {
            exploding_ = true;
            explosionTimer_ = 0.4f;
            size_ = { 60.f, 60.f };
            pos_.x -= 22.f; pos_.y -= 25.f;
            vel_ = { 0.f, 0.f };
            return;
        }
    }
}

void Rocket::draw(sf::RenderWindow& window, bool debugHitboxes, bool debugFull) const {
    HitBox b = hitbox();
    if (exploding_) {
        sf::CircleShape c(b.w * 0.5f);
        c.setPosition({ b.x, b.y });
        c.setFillColor(sf::Color(255, 160, 60, 200));
        c.setOutlineColor(sf::Color(255, 220, 40));
        c.setOutlineThickness(2.f);
        window.draw(c);
    } else {
        Projectile::draw(window, debugHitboxes, debugFull);
        return;
    }
    if (debugHitboxes || debugFull) drawHitBox(window, b, sf::Color::Yellow);
}
