#include "PauseState.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include "MenuState.h"
#include "ShopState.h"
#include "SettingsState.h"
#include "../core/GameApp.h"
#include "../core/Constants.h"

void PauseState::onEnter(GameApp&) {
    DynArray<std::string> items;
    items.push("Resume");
    items.push("Open Shop");
    items.push("Settings");
    items.push("Save & Logout");
    items.push("Exit to Main Menu");
    menu_.setItems(items);
}

void PauseState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Up)   menu_.moveUp();
        if (k->code == sf::Keyboard::Key::Down) menu_.moveDown();
        if (k->code == sf::Keyboard::Key::Escape || k->code == sf::Keyboard::Key::P) app.popOverlay();
        if (k->code == sf::Keyboard::Key::Enter) {
            int sel = menu_.selected();
            if      (sel == 0) app.popOverlay();
            else if (sel == 1) app.pushOverlay(new ShopState());
            else if (sel == 2) app.pushOverlay(new SettingsState());
            else if (sel == 3) { app.session().save(); app.session().logout(); app.requestState(new MenuState()); }
            else if (sel == 4) { app.session().save(); app.requestState(new MenuState()); }
        }
    }
}

void PauseState::update(float, GameApp&) {}

void PauseState::draw(sf::RenderWindow& window, GameApp& app) const {
    sf::RectangleShape dim({ float(constants::WINDOW_W), float(constants::WINDOW_H) });
    dim.setFillColor(sf::Color(0, 0, 0, 180));
    window.draw(dim);

    sf::Font& font = app.assets().getFont("game.ttf");
    sf::Text t(font, "PAUSED", 36);
    t.setPosition({ constants::WINDOW_W * 0.5f - 70.f, 80.f });
    t.setFillColor(sf::Color::White);
    window.draw(t);

    menu_.draw(window, font, constants::WINDOW_W * 0.5f - 80.f, 180.f, 20,
               sf::Color(200, 220, 240), sf::Color(255, 230, 80));
}
