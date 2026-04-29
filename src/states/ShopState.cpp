#include "ShopState.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <sstream>
#include "../core/GameApp.h"
#include "../core/Constants.h"

namespace {
struct Item { const char* label; int cost; int kind; };
const Item ITEMS[] = {
    { "Extra Life (50)",                50, 0 },
    { "Speed Boost 30s (20)",           20, 1 },
    { "Snowball Power level (30)",      30, 2 },
    { "Distance Increase level (25)",   25, 3 },
    { "Balloon Mode 30s (35)",          35, 4 },
    { "Close",                           0, 5 },
};
const std::size_t N = sizeof(ITEMS) / sizeof(ITEMS[0]);
}

void ShopState::onEnter(GameApp&) {
    DynArray<std::string> items;
    for (std::size_t i = 0; i < N; ++i) items.push(ITEMS[i].label);
    menu_.setItems(items);
}

void ShopState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Up)   menu_.moveUp();
        if (k->code == sf::Keyboard::Key::Down) menu_.moveDown();
        if (k->code == sf::Keyboard::Key::Escape) app.popOverlay();
        if (k->code == sf::Keyboard::Key::Enter) {
            int sel = menu_.selected();
            const Item& it = ITEMS[sel];
            if (it.kind == 5) { app.popOverlay(); return; }
            auto* prog = app.session().progress().findOrCreate(app.session().userId());
            if (prog->gemCount < it.cost) { status_ = "Not enough gems."; return; }
            prog->gemCount -= it.cost;
            switch (it.kind) {
                case 0: prog->livesRemaining += 1; status_ = "Gained 1 life."; break;
                case 1: status_ = "Speed Boost queued for next level."; break;
                case 2: status_ = "Snowball Power queued for next level."; break;
                case 3: status_ = "Distance Increase queued for next level."; break;
                case 4: status_ = "Balloon Mode queued for next level."; break;
            }
            app.session().progress().upsert(*prog);
        }
    }
}

void ShopState::update(float, GameApp&) {}

void ShopState::draw(sf::RenderWindow& window, GameApp& app) const {
    sf::RectangleShape dim({ float(constants::WINDOW_W), float(constants::WINDOW_H) });
    dim.setFillColor(sf::Color(0, 0, 0, 200));
    window.draw(dim);

    sf::Font& font = app.assets().getFont("game.ttf");
    sf::Text t(font, "SHOP", 32);
    t.setPosition({ constants::WINDOW_W * 0.5f - 40.f, 50.f });
    t.setFillColor(sf::Color::White);
    window.draw(t);

    auto* prog = app.session().progress().findOrCreate(app.session().userId());
    std::ostringstream o; o << "Gems: " << prog->gemCount;
    sf::Text g(font, o.str(), 16);
    g.setPosition({ constants::WINDOW_W * 0.5f - 40.f, 100.f });
    g.setFillColor(sf::Color(120, 220, 255));
    window.draw(g);

    menu_.draw(window, font, constants::WINDOW_W * 0.5f - 140.f, 150.f, 18,
               sf::Color(200, 220, 240), sf::Color(255, 230, 80));

    if (!status_.empty()) {
        sf::Text s(font, status_, 14);
        s.setPosition({ constants::WINDOW_W * 0.5f - 140.f, float(constants::WINDOW_H) - 60.f });
        s.setFillColor(sf::Color(180, 220, 180));
        window.draw(s);
    }
}
