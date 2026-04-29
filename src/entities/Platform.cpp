#include "Platform.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include "../core/Constants.h"

Platform::Platform(float x, float y, float w, float h) : size_(w, h) {
    pos_ = { x, y };
}

void Platform::update(float, World&) {
    // Static.
}

void Platform::draw(sf::RenderWindow& window,
                    bool debugHitboxes, bool debugFull) const {
    sf::RectangleShape rect({ size_.x, size_.y });
    rect.setPosition({ pos_.x, pos_.y });
    rect.setFillColor(sf::Color(180, 200, 230));
    rect.setOutlineColor(sf::Color(80, 100, 140));
    rect.setOutlineThickness(1.f);
    window.draw(rect);

    if (debugHitboxes || debugFull) {
        sf::Color c(0, 128, 255, 255);
        drawHitBox(window, hitbox(), c);
    }
}
