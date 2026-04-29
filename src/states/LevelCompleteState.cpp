#include "LevelCompleteState.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <sstream>
#include "PlayState.h"
#include "../core/GameApp.h"
#include "../core/Constants.h"

LevelCompleteState::LevelCompleteState(int finishedLevel, int score, int gems)
    : finishedLevel_(finishedLevel), score_(score), gems_(gems) {}

void LevelCompleteState::onEnter(GameApp& app) {
    app.audio().playMusic("snow_bros_theme_02.ogg", false);
}

void LevelCompleteState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Enter) {
            app.requestState(new PlayState(false));
        }
    }
}

void LevelCompleteState::update(float dt, GameApp& app) {
    autoTimer_ -= dt;
    if (autoTimer_ <= 0.f) {
        app.requestState(new PlayState(false));
    }
}

void LevelCompleteState::draw(sf::RenderWindow& window, GameApp& app) const {
    sf::RectangleShape bg({ float(constants::WINDOW_W), float(constants::WINDOW_H) });
    bg.setFillColor(sf::Color(20, 60, 30));
    window.draw(bg);

    sf::Font& font = app.assets().getFont("game.ttf");
    sf::Text t(font, "LEVEL CLEARED", 36);
    t.setPosition({ constants::WINDOW_W * 0.5f - 140.f, 120.f });
    t.setFillColor(sf::Color(220, 255, 180));
    window.draw(t);

    std::ostringstream o;
    o << "Level " << finishedLevel_ << "    Score " << score_ << "    Gems " << gems_;
    sf::Text s(font, o.str(), 18);
    s.setPosition({ constants::WINDOW_W * 0.5f - 200.f, 200.f });
    s.setFillColor(sf::Color::White);
    window.draw(s);

    sf::Text hint(font, "Enter or wait to continue…", 14);
    hint.setPosition({ constants::WINDOW_W * 0.5f - 100.f, float(constants::WINDOW_H) - 60.f });
    hint.setFillColor(sf::Color(180, 200, 220));
    window.draw(hint);
}
