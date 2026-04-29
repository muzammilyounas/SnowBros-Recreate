#include "MenuState.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include "LoginState.h"
#include "CharSelectState.h"
#include "LeaderboardState.h"
#include "../core/GameApp.h"
#include "../core/Constants.h"

void MenuState::onEnter(GameApp& app) {
    DynArray<std::string> items;
    if (app.session().isLoggedIn()) {
        items.push("New Game");
        items.push("Continue");
        items.push("Leaderboard");
        items.push("Logout");
        items.push("Exit");
    } else {
        items.push("Login / Register");
        items.push("Leaderboard");
        items.push("Exit");
    }
    menu_.setItems(items);
    app.audio().playMusic("snow_bros_theme_01.ogg");
}

void MenuState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Up)   menu_.moveUp();
        if (k->code == sf::Keyboard::Key::Down) menu_.moveDown();
        if (k->code == sf::Keyboard::Key::Enter) {
            int sel = menu_.selected();
            if (app.session().isLoggedIn()) {
                if      (sel == 0) app.requestState(new CharSelectState(true));
                else if (sel == 1) app.requestState(new CharSelectState(false));
                else if (sel == 2) app.requestState(new LeaderboardState());
                else if (sel == 3) { app.session().logout(); app.requestState(new MenuState()); }
                else if (sel == 4) app.quit();
            } else {
                if      (sel == 0) app.requestState(new LoginState());
                else if (sel == 1) app.requestState(new LeaderboardState());
                else if (sel == 2) app.quit();
            }
        }
        if (k->code == sf::Keyboard::Key::Escape) app.quit();
    }
}

void MenuState::update(float, GameApp&) {}

void MenuState::draw(sf::RenderWindow& window, GameApp& app) const {
    sf::Font& font = app.assets().getFont("game.ttf");

    sf::RectangleShape bg({ float(constants::WINDOW_W), float(constants::WINDOW_H) });
    bg.setFillColor(sf::Color(15, 25, 45));
    window.draw(bg);

    sf::Text title(font, "SNOW BROS", 56);
    title.setPosition({ constants::WINDOW_W * 0.5f - 130.f, 80.f });
    title.setFillColor(sf::Color(180, 230, 255));
    title.setOutlineColor(sf::Color(40, 60, 100));
    title.setOutlineThickness(3.f);
    window.draw(title);

    sf::Text sub(font, "OOP Project Spring 2026", 14);
    sub.setPosition({ constants::WINDOW_W * 0.5f - 100.f, 156.f });
    sub.setFillColor(sf::Color(150, 180, 220));
    window.draw(sub);

    if (app.session().isLoggedIn()) {
        sf::Text who(font, "Logged in as " + app.session().username(), 14);
        who.setPosition({ 20.f, 20.f });
        who.setFillColor(sf::Color(200, 220, 220));
        window.draw(who);
    }

    menu_.draw(window, font, constants::WINDOW_W * 0.5f - 80.f, 240.f, 22,
               sf::Color(180, 200, 220), sf::Color(255, 230, 80));

    sf::Text hint(font, "Up/Down: select   Enter: confirm   Esc: exit", 12);
    hint.setPosition({ 20.f, constants::WINDOW_H - 28.f });
    hint.setFillColor(sf::Color(140, 160, 180));
    window.draw(hint);
}
