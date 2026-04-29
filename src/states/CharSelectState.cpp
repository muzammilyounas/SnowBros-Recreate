#include "CharSelectState.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include "PlayState.h"
#include "MenuState.h"
#include "../core/GameApp.h"
#include "../core/Constants.h"

CharSelectState::CharSelectState(bool newGame) : newGame_(newGame) {}

void CharSelectState::onEnter(GameApp&) {}

void CharSelectState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Escape) { app.requestState(new MenuState()); return; }
        if (k->code == sf::Keyboard::Key::Up)   { if (cursor_ > 0) --cursor_; }
        if (k->code == sf::Keyboard::Key::Down) {
            int max = multi_ ? 2 : 1;
            if (cursor_ < max) ++cursor_;
        }
        if (k->code == sf::Keyboard::Key::Left || k->code == sf::Keyboard::Key::Right) {
            int delta = (k->code == sf::Keyboard::Key::Left) ? -1 : 1;
            if (cursor_ == 0) { multi_ = !multi_; if (!multi_ && cursor_ == 2) cursor_ = 1; }
            else if (cursor_ == 1) { charP1_ = (charP1_ + delta + 3) % 3; }
            else if (cursor_ == 2) { charP2_ = (charP2_ + delta + 3) % 3; }
        }
        if (k->code == sf::Keyboard::Key::Enter) {
            app.session().setSelection(charP1_, charP2_, multi_);
            app.requestState(new PlayState(newGame_));
        }
    }
}

void CharSelectState::update(float, GameApp&) {}

void CharSelectState::draw(sf::RenderWindow& window, GameApp& app) const {
    sf::Font& font = app.assets().getFont("game.ttf");

    sf::RectangleShape bg({ float(constants::WINDOW_W), float(constants::WINDOW_H) });
    bg.setFillColor(sf::Color(15, 25, 45));
    window.draw(bg);

    sf::Text title(font, "CHARACTER SELECT", 28);
    title.setPosition({ constants::WINDOW_W * 0.5f - 150.f, 50.f });
    title.setFillColor(sf::Color(200, 230, 255));
    window.draw(title);

    const char* names[3]   = { "Nick", "Tom", "Frosty" };
    const char* descs[3]   = { "Default snowman.", "Faster movement.", "Longer snowball range." };
    sf::Color   colours[3] = { sf::Color(120, 180, 240), sf::Color(120, 220, 120), sf::Color(220, 220, 120) };

    auto row = [&](float y, const char* label, int idx, bool active) {
        sf::Text l(font, label, 16); l.setPosition({ 60.f, y });
        l.setFillColor(active ? sf::Color(255, 230, 80) : sf::Color(180, 200, 220));
        window.draw(l);
        sf::RectangleShape box({ 40.f, 50.f });
        box.setPosition({ 200.f, y - 8.f });
        box.setFillColor(colours[idx]);
        box.setOutlineColor(sf::Color::Black);
        box.setOutlineThickness(2.f);
        window.draw(box);
        sf::Text n(font, names[idx], 18); n.setPosition({ 260.f, y - 4.f });
        n.setFillColor(sf::Color::White); window.draw(n);
        sf::Text d(font, descs[idx], 12); d.setPosition({ 260.f, y + 22.f });
        d.setFillColor(sf::Color(180, 200, 220)); window.draw(d);
    };

    sf::Text mode(font, std::string("Mode: <") + (multi_ ? " 2 PLAYERS " : " 1 PLAYER  ") + ">", 18);
    mode.setPosition({ 60.f, 130.f });
    mode.setFillColor(cursor_ == 0 ? sf::Color(255, 230, 80) : sf::Color(180, 200, 220));
    window.draw(mode);

    row(200.f, "P1: ", charP1_, cursor_ == 1);
    if (multi_) row(280.f, "P2: ", charP2_, cursor_ == 2);

    sf::Text hint(font, "Up/Down: row   Left/Right: choose   Enter: start   Esc: back", 12);
    hint.setPosition({ 40.f, float(constants::WINDOW_H) - 28.f });
    hint.setFillColor(sf::Color(140, 160, 180));
    window.draw(hint);
}
