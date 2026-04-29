#pragma once

#include "AppState.h"

class LevelCompleteState : public AppState {
public:
    LevelCompleteState(int finishedLevel, int score, int gems);

    void onEnter(GameApp& app) override;
    void handleEvent(const sf::Event&, GameApp&) override;
    void update(float dt, GameApp& app) override;
    void draw(sf::RenderWindow& window, GameApp& app) const override;
    const char* name() const override { return "LevelCompleteState"; }

private:
    int   finishedLevel_;
    int   score_;
    int   gems_;
    float autoTimer_ = 2.5f;
};
