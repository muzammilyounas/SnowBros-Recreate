#include "LeaderboardState.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <sstream>
#include <iomanip>
#include "MenuState.h"
#include "../core/GameApp.h"
#include "../core/Constants.h"

void LeaderboardState::onEnter(GameApp&) {}

void LeaderboardState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Escape || k->code == sf::Keyboard::Key::Enter) {
            app.requestState(new MenuState());
        }
    }
}

void LeaderboardState::update(float, GameApp&) {}

void LeaderboardState::draw(sf::RenderWindow& window, GameApp& app) const {
    sf::RectangleShape bg({ float(constants::WINDOW_W), float(constants::WINDOW_H) });
    bg.setFillColor(sf::Color(20, 30, 50));
    window.draw(bg);

    sf::Font& font = app.assets().getFont("game.ttf");
    sf::Text t(font, "LEADERBOARD", 32);
    t.setPosition({ constants::WINDOW_W * 0.5f - 110.f, 40.f });
    t.setFillColor(sf::Color(220, 230, 255));
    window.draw(t);

    auto top = app.session().leaderboard().topN(10);
    if (top.size() == 0) {
        sf::Text empty(font, "No scores yet — go play!", 16);
        empty.setPosition({ constants::WINDOW_W * 0.5f - 120.f, 200.f });
        empty.setFillColor(sf::Color(180, 200, 220));
        window.draw(empty);
    } else {
        for (std::size_t i = 0; i < top.size(); ++i) {
            const auto& e = top[i];
            std::ostringstream o;
            o << std::setw(2) << (i + 1) << ".  "
              << std::left << e.username
              << "    score=" << e.score
              << "    lvl=" << e.levelReached
              << "    " << e.recordedAt;
            sf::Text row(font, o.str(), 14);
            row.setPosition({ 60.f, 110.f + float(i) * 28.f });
            row.setFillColor(i == 0 ? sf::Color(255, 230, 80) : sf::Color::White);
            window.draw(row);
        }
    }

    sf::Text hint(font, "Press Enter or Esc to return", 12);
    hint.setPosition({ constants::WINDOW_W * 0.5f - 100.f, float(constants::WINDOW_H) - 40.f });
    hint.setFillColor(sf::Color(140, 160, 180));
    window.draw(hint);
}
