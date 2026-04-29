#include "Entity.h"

#include <SFML/Graphics/RectangleShape.hpp>

void Entity::drawHitBox(sf::RenderWindow& window, const HitBox& box,
                        sf::Color colour) {
    sf::RectangleShape r({ box.w, box.h });
    r.setPosition({ box.x, box.y });
    r.setFillColor(sf::Color::Transparent);
    r.setOutlineColor(colour);
    r.setOutlineThickness(1.f);
    window.draw(r);
}
