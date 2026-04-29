#include "Projectile.h"

#include <SFML/Graphics/RectangleShape.hpp>

Projectile::Projectile(Vec2 pos, Vec2 dir, float speed) {
    pos_ = pos;
    Vec2 d = dir.normalized();
    vel_ = { d.x * speed, d.y * speed };
}

void Projectile::draw(sf::RenderWindow& window, bool debugHitboxes, bool debugFull) const {
    HitBox b = hitbox();
    sf::RectangleShape r({ b.w, b.h });
    r.setPosition({ b.x, b.y });
    r.setFillColor(sf::Color(255, 220, 80));
    r.setOutlineColor(sf::Color::Black);
    r.setOutlineThickness(1.f);
    window.draw(r);
    if (debugHitboxes || debugFull) drawHitBox(window, b, sf::Color::Yellow);
}
