#include "StarPickerState.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include "../core/GameApp.h"
#include "../core/Constants.h"
#include "../entities/Player.h"
#include "../util/Rng.h"

namespace {
const char* POWERUP_NAMES[5] = {
    "Speed Boost (15s)",
    "Snowball Power (level)",
    "Distance Increase (level)",
    "Balloon Mode (10s)",
    "Extra Life",
};
}

StarPickerState::StarPickerState(Player* recipient) : recipient_(recipient) {}

void StarPickerState::onEnter(GameApp&) {
    int taken[5] = { 0, 0, 0, 0, 0 };
    for (int i = 0; i < 3; ++i) {
        int pick;
        do { pick = Rng::intRange(0, 4); } while (taken[pick]);
        taken[pick] = 1;
        options_[i] = pick;
    }
}

void StarPickerState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Left)  cursor_ = (cursor_ + 2) % 3;
        if (k->code == sf::Keyboard::Key::Right) cursor_ = (cursor_ + 1) % 3;
        if (k->code == sf::Keyboard::Key::Enter && recipient_) {
            switch (options_[cursor_]) {
                case 0: recipient_->powerups().applySpeed(15.f); break;
                case 1: recipient_->stats().oneHitEncase   = true; break;
                case 2: recipient_->stats().fullScreenWrap = true; break;
                case 3: recipient_->powerups().applyBalloon(10.f); break;
                case 4: recipient_->stats().lives += 1; break;
            }
            app.popOverlay();
        }
    }
}

void StarPickerState::update(float, GameApp&) {}

void StarPickerState::draw(sf::RenderWindow& window, GameApp& app) const {
    sf::RectangleShape dim({ float(constants::WINDOW_W), float(constants::WINDOW_H) });
    dim.setFillColor(sf::Color(0, 0, 0, 200));
    window.draw(dim);

    sf::Font& font = app.assets().getFont("game.ttf");
    sf::Text t(font, "CHOOSE A POWER-UP", 22);
    t.setPosition({ constants::WINDOW_W * 0.5f - 130.f, 80.f });
    t.setFillColor(sf::Color(255, 230, 80));
    window.draw(t);

    for (int i = 0; i < 3; ++i) {
        sf::RectangleShape box({ 200.f, 80.f });
        box.setPosition({ 60.f + i * 230.f, 180.f });
        box.setFillColor(sf::Color(40, 60, 90));
        box.setOutlineColor(i == cursor_ ? sf::Color(255, 230, 80) : sf::Color(80, 100, 140));
        box.setOutlineThickness(2.f);
        window.draw(box);

        sf::Text n(font, POWERUP_NAMES[options_[i]], 14);
        n.setPosition({ 70.f + i * 230.f, 210.f });
        n.setFillColor(sf::Color::White);
        window.draw(n);
    }

    sf::Text hint(font, "Left/Right: choose   Enter: apply", 12);
    hint.setPosition({ 60.f, float(constants::WINDOW_H) - 60.f });
    hint.setFillColor(sf::Color(140, 160, 180));
    window.draw(hint);
}
