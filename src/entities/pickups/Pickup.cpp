#include "Pickup.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include "../Player.h"
#include "../Platform.h"
#include "../../core/Constants.h"
#include "../../core/GameApp.h"
#include "../../core/AssetManager.h"
#include "../../levels/World.h"
#include "../../util/SpriteSheet.h"

Pickup::Pickup(Vec2 spawn, float lifetime) : lifetime_(lifetime) {
    pos_ = spawn;
}

Pickup::~Pickup() {
    delete sprite_;
}

void Pickup::initSprite(World& world) {
    auto& reg = SpriteSheet::instance();
    if (!reg.hasFrame("Items.png", itemFrame())) { spriteInit_ = true; return; }
    sf::Texture& tex = world.app().assets().getTexture("Items.png");
    delete sprite_;
    sprite_ = new sf::Sprite(tex);
    sprite_->setTextureRect(reg.frame("Items.png", itemFrame()));
    spriteInit_ = true;
}

void Pickup::update(float dt, World& world) {
    if (!spriteInit_) initSprite(world);

    lifetime_ -= dt;
    if (lifetime_ <= 0.f) { alive_ = false; return; }

    if (applyGravity_) {
        vel_.y += constants::GRAVITY * 0.4f * dt;
        if (vel_.y > 240.f) vel_.y = 240.f;
        pos_ += vel_ * dt;
        HitBox b = hitbox();
        for (std::size_t i = 0; i < world.platformCount(); ++i) {
            HitBox pb = world.platform(i)->hitbox();
            if (b.intersects(pb) && b.centre().y < pb.centre().y) {
                pos_.y = pb.y - size_.y;
                vel_.y = 0.f;
                break;
            }
        }
        if (pos_.y + size_.y > constants::PLAY_H) {
            pos_.y = constants::PLAY_H - size_.y;
            vel_.y = 0.f;
        }
    }

    HitBox b = hitbox();
    for (std::size_t i = 0; i < world.playerCount(); ++i) {
        Player* p = world.player(i);
        if (!p->alive()) continue;
        if (b.intersects(p->hitbox())) {
            onCollect(*p, world);
            alive_ = false;
            return;
        }
    }
}

void Pickup::draw(sf::RenderWindow& window, bool debugHitboxes, bool debugFull) const {
    HitBox b = hitbox();
    if (sprite_) {
        sf::IntRect r = sprite_->getTextureRect();
        float fw = static_cast<float>(r.size.x);
        float fh = static_cast<float>(r.size.y);
        if (fw > 0.f && fh > 0.f) {
            float scale = b.h / fh;
            sprite_->setScale({ scale, scale });
            sprite_->setPosition({
                b.x + b.w * 0.5f - fw * scale * 0.5f,
                b.y + b.h - fh * scale
            });
            window.draw(*sprite_);
        }
    } else {
        sf::RectangleShape r({ b.w, b.h });
        r.setPosition({ b.x, b.y });
        r.setFillColor(iconColour());
        r.setOutlineColor(sf::Color::Black);
        r.setOutlineThickness(1.f);
        window.draw(r);
    }
    if (debugHitboxes || debugFull) drawHitBox(window, b, sf::Color::Magenta);
}
