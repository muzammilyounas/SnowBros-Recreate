#include "GameOverState.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <sstream>
#include "MenuState.h"
#include "../core/GameApp.h"
#include "../core/Constants.h"

GameOverState::GameOverState(int finalScore, int reachedLevel)
    : finalScore_(finalScore), reachedLevel_(reachedLevel) {}

void GameOverState::onEnter(GameApp&) {}

void GameOverState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Enter || k->code == sf::Keyboard::Key::Escape) {
            app.requestState(new MenuState());
        }
    }
}

void GameOverState::update(float, GameApp&) {}

void GameOverState::draw(sf::RenderWindow& window, GameApp& app) const {
    sf::RectangleShape bg({ float(constants::WINDOW_W), float(constants::WINDOW_H) });
    bg.setFillColor(sf::Color(60, 10, 20));
    window.draw(bg);

    sf::Font& font = app.assets().getFont("game.ttf");
    sf::Text t(font, "GAME OVER", 48);
    t.setPosition({ constants::WINDOW_W * 0.5f - 130.f, 120.f });
    t.setFillColor(sf::Color(255, 200, 200));
    window.draw(t);

    std::ostringstream o;
    o << "Score: " << finalScore_ << "    Level reached: " << reachedLevel_;
    sf::Text s(font, o.str(), 18);
    s.setPosition({ constants::WINDOW_W * 0.5f - 200.f, 220.f });
    s.setFillColor(sf::Color::White);
    window.draw(s);

    sf::Text hint(font, "Press Enter to return to main menu", 14);
    hint.setPosition({ constants::WINDOW_W * 0.5f - 130.f, float(constants::WINDOW_H) - 60.f });
    hint.setFillColor(sf::Color(180, 200, 220));
    window.draw(hint);
}
