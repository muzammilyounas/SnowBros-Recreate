#include "LoginState.h"

#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include "MenuState.h"
#include "../core/GameApp.h"
#include "../core/Constants.h"

void LoginState::onEnter(GameApp&) {}

void LoginState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* tx = event.getIf<sf::Event::TextEntered>()) {
        char32_t ch = tx->unicode;
        std::string* target = nullptr;
        switch (field_) {
            case Field::Username: target = &username_; break;
            case Field::Password: target = &password_; break;
            case Field::Email:    target = &email_;    break;
        }
        if (!target) return;
        if (ch == 8) {
            if (!target->empty()) target->pop_back();
        } else if (ch == '\r' || ch == '\n' || ch == '\t') {
            return;
        } else if (ch >= 32 && ch < 127) {
            if (target->size() < 64) target->push_back(static_cast<char>(ch));
        }
    }
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Escape) app.requestState(new MenuState());
        if (k->code == sf::Keyboard::Key::Tab) {
            if (k->shift) { mode_ = (mode_ == Mode::Login ? Mode::Register : Mode::Login); status_.clear(); }
            else {
                if (field_ == Field::Username) field_ = Field::Password;
                else if (field_ == Field::Password) field_ = (mode_ == Mode::Register ? Field::Email : Field::Username);
                else field_ = Field::Username;
            }
        }
        if (k->code == sf::Keyboard::Key::Enter) apply(app);
    }
}

void LoginState::apply(GameApp& app) {
    if (mode_ == Mode::Register) {
        std::string err;
        int id = app.session().users().registerUser(username_, password_, email_, err);
        if (id == 0) { status_ = err.empty() ? "Registration failed." : err; return; }
        app.session().login(id, username_);
        app.requestState(new MenuState());
    } else {
        int id = app.session().users().login(username_, password_);
        if (id == 0) { status_ = "Login failed."; return; }
        app.session().login(id, username_);
        app.requestState(new MenuState());
    }
}

void LoginState::update(float dt, GameApp&) { blinkTimer_ += dt; }

void LoginState::draw(sf::RenderWindow& window, GameApp& app) const {
    sf::Font& font = app.assets().getFont("game.ttf");

    sf::RectangleShape bg({ float(constants::WINDOW_W), float(constants::WINDOW_H) });
    bg.setFillColor(sf::Color(15, 25, 45));
    window.draw(bg);

    sf::Text title(font, mode_ == Mode::Login ? "LOGIN" : "REGISTER", 36);
    title.setPosition({ constants::WINDOW_W * 0.5f - 80.f, 60.f });
    title.setFillColor(sf::Color(200, 230, 255));
    window.draw(title);

    auto drawField = [&](float y, const char* label, const std::string& value, bool active, bool mask) {
        sf::Text l(font, label, 14);
        l.setPosition({ 200.f, y });
        l.setFillColor(sf::Color(180, 200, 220));
        window.draw(l);

        sf::RectangleShape box({ 320.f, 28.f });
        box.setPosition({ 200.f, y + 18.f });
        box.setFillColor(sf::Color(30, 40, 60));
        box.setOutlineColor(active ? sf::Color(255, 220, 80) : sf::Color(80, 100, 140));
        box.setOutlineThickness(1.5f);
        window.draw(box);

        std::string disp = mask ? std::string(value.size(), '*') : value;
        if (active && static_cast<int>(blinkTimer_ * 2.f) % 2 == 0) disp += "_";
        sf::Text v(font, disp, 16);
        v.setPosition({ 208.f, y + 20.f });
        v.setFillColor(sf::Color::White);
        window.draw(v);
    };

    drawField(160.f, "Username", username_, field_ == Field::Username, false);
    drawField(220.f, "Password", password_, field_ == Field::Password, true);
    if (mode_ == Mode::Register) drawField(280.f, "Email (optional)", email_, field_ == Field::Email, false);

    sf::Text hint(font, "Tab: next field   Shift+Tab: toggle Login/Register   Enter: submit   Esc: back", 12);
    hint.setPosition({ 40.f, float(constants::WINDOW_H) - 60.f });
    hint.setFillColor(sf::Color(140, 160, 180));
    window.draw(hint);

    if (!status_.empty()) {
        sf::Text s(font, status_, 14);
        s.setPosition({ 200.f, float(constants::WINDOW_H) - 100.f });
        s.setFillColor(sf::Color(255, 160, 160));
        window.draw(s);
    }
}
