#include "Hud.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <sstream>
#include "../core/GameApp.h"
#include "../core/Constants.h"
#include "../entities/Player.h"
#include "../entities/enemies/bosses/Boss.h"
#include "../levels/World.h"

namespace {
sf::Text makeText(sf::Font& font, const std::string& s, unsigned size, sf::Vector2f pos, sf::Color c) {
    sf::Text t(font, s, size);
    t.setPosition(pos);
    t.setFillColor(c);
    return t;
}
}

void Hud::draw(sf::RenderWindow& window, GameApp& app, World& world,
               int levelNumber, int totalLevels) const {
    sf::Font& font = app.assets().getFont("game.ttf");

    // Backdrop strip behind HUD.
    sf::RectangleShape strip({ float(constants::WINDOW_W), 60.f });
    strip.setPosition({ 0.f, constants::PLAY_H });
    strip.setFillColor(sf::Color(20, 24, 40));
    strip.setOutlineColor(sf::Color(60, 80, 120));
    strip.setOutlineThickness(1.f);
    window.draw(strip);

    // Level indicator.
    {
        std::ostringstream o;
        o << "LEVEL " << levelNumber << " / " << totalLevels;
        sf::Text t = makeText(font, o.str(), 18, { constants::WINDOW_W * 0.5f - 60.f, constants::PLAY_H + 6.f },
                              sf::Color(220, 220, 240));
        window.draw(t);
    }

    // Per-player stats.
    for (std::size_t i = 0; i < world.playerCount(); ++i) {
        Player* p = world.player(i);
        const Stats& s = p->stats();
        float x = (i == 0) ? 8.f : float(constants::WINDOW_W) - 200.f;

        std::ostringstream o;
        o << "P" << (i + 1) << "  Score " << s.score;
        window.draw(makeText(font, o.str(), 16, { x, constants::PLAY_H + 6.f },  sf::Color::White));

        std::ostringstream l;
        l << "Lives " << s.lives << "  Gems " << s.gems;
        window.draw(makeText(font, l.str(), 14, { x, constants::PLAY_H + 28.f },  sf::Color(200, 220, 255)));

        if (s.oneHitEncase || s.fullScreenWrap) {
            std::ostringstream pw;
            if (s.oneHitEncase)   pw << "[1-Hit] ";
            if (s.fullScreenWrap) pw << "[Wrap] ";
            window.draw(makeText(font, pw.str(), 12, { x, constants::PLAY_H + 44.f }, sf::Color(255, 220, 120)));
        }
        if (p->powerups().speedRemaining() > 0.f) {
            std::ostringstream pw;
            pw << "Speed " << static_cast<int>(p->powerups().speedRemaining()) << "s";
            window.draw(makeText(font, pw.str(), 12, { x + 110.f, constants::PLAY_H + 44.f }, sf::Color(180, 255, 180)));
        }
    }

    // Boss HP bar.
    if (Boss* b = world.boss()) {
        sf::RectangleShape bg({ 360.f, 12.f });
        bg.setPosition({ float(constants::WINDOW_W) * 0.5f - 180.f, 6.f });
        bg.setFillColor(sf::Color(60, 0, 0));
        bg.setOutlineColor(sf::Color::White);
        bg.setOutlineThickness(1.f);
        window.draw(bg);
        float pct = (b->maxHp() > 0) ? float(b->hp()) / float(b->maxHp()) : 0.f;
        sf::RectangleShape fg({ 360.f * pct, 12.f });
        fg.setPosition({ float(constants::WINDOW_W) * 0.5f - 180.f, 6.f });
        fg.setFillColor(sf::Color(220, 60, 60));
        window.draw(fg);
        window.draw(makeText(font, "BOSS", 12, { float(constants::WINDOW_W) * 0.5f - 22.f, 22.f }, sf::Color::White));
    }

    // FPS / debug overlay.
    if (app.debugFull()) {
        std::ostringstream o;
        o << "Enemies: " << world.standardEnemiesRemaining()
          << "  Snow: " << world.snowballCount()
          << "  Proj: " << world.projectileCount();
        window.draw(makeText(font, o.str(), 12, { 8.f, 4.f }, sf::Color::Yellow));
    }
}
