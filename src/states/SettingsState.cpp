#include "SettingsState.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <sstream>
#include "../core/GameApp.h"
#include "../core/Constants.h"

void SettingsState::onEnter(GameApp&) {
    DynArray<std::string> items;
    items.push("Volume -");
    items.push("Volume +");
    items.push("Toggle Mute");
    items.push("Close");
    menu_.setItems(items);
}

void SettingsState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Up)   menu_.moveUp();
        if (k->code == sf::Keyboard::Key::Down) menu_.moveDown();
        if (k->code == sf::Keyboard::Key::Escape) app.popOverlay();
        if (k->code == sf::Keyboard::Key::Enter) {
            int sel = menu_.selected();
            if      (sel == 0) app.audio().setMasterVolume(app.audio().masterVolume() - 10.f);
            else if (sel == 1) app.audio().setMasterVolume(app.audio().masterVolume() + 10.f);
            else if (sel == 2) app.audio().setMuted(!app.audio().isMuted());
            else if (sel == 3) app.popOverlay();
        }
    }
}

void SettingsState::update(float, GameApp&) {}

void SettingsState::draw(sf::RenderWindow& window, GameApp& app) const {
    sf::RectangleShape dim({ float(constants::WINDOW_W), float(constants::WINDOW_H) });
    dim.setFillColor(sf::Color(0, 0, 0, 200));
    window.draw(dim);

    sf::Font& font = app.assets().getFont("game.ttf");
    sf::Text t(font, "SETTINGS", 28);
    t.setPosition({ constants::WINDOW_W * 0.5f - 70.f, 80.f });
    t.setFillColor(sf::Color::White);
    window.draw(t);

    std::ostringstream o; o << "Volume: " << int(app.audio().masterVolume());
    sf::Text v(font, o.str(), 16);
    v.setPosition({ constants::WINDOW_W * 0.5f - 60.f, 130.f });
    v.setFillColor(sf::Color(180, 220, 220));
    window.draw(v);

    if (app.audio().isMuted()) {
        sf::Text m(font, "[MUTED]", 14);
        m.setPosition({ constants::WINDOW_W * 0.5f + 30.f, 132.f });
        m.setFillColor(sf::Color(255, 100, 100));
        window.draw(m);
    }

    menu_.draw(window, font, constants::WINDOW_W * 0.5f - 80.f, 180.f, 18,
               sf::Color(200, 220, 240), sf::Color(255, 230, 80));
}
