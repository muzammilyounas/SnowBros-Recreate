#pragma once

#include "AppState.h"

class GameOverState : public AppState {
public:
    GameOverState(int finalScore, int reachedLevel);

    void onEnter(GameApp& app) override;
    void handleEvent(const sf::Event&, GameApp&) override;
    void update(float dt, GameApp& app) override;
    void draw(sf::RenderWindow& window, GameApp& app) const override;
    const char* name() const override { return "GameOverState"; }

private:
    int finalScore_;
    int reachedLevel_;
};
