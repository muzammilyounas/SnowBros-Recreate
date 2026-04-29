#pragma once

#include "AppState.h"
#include <string>

// LoginState — username / password entry. Mode toggles with TAB between
// Login and Register. Both routes commit to UserDb on success and push a
// MenuState.
class LoginState : public AppState {
public:
    void onEnter(GameApp& app) override;
    void handleEvent(const sf::Event&, GameApp&) override;
    void update(float dt, GameApp& app) override;
    void draw(sf::RenderWindow& window, GameApp& app) const override;
    const char* name() const override { return "LoginState"; }

private:
    enum class Field { Username, Password, Email };
    enum class Mode  { Login, Register };

    void apply(GameApp& app);

    std::string username_;
    std::string password_;
    std::string email_;
    std::string status_;
    Field       field_ = Field::Username;
    Mode        mode_  = Mode::Login;
    float       blinkTimer_ = 0.f;
};
