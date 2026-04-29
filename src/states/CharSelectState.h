#pragma once

#include "AppState.h"

// CharSelectState — choose between solo and 2-player, then pick characters.
// Three characters are exposed: Nick / Tom / Frosty.
class CharSelectState : public AppState {
public:
    explicit CharSelectState(bool newGame);

    void onEnter(GameApp& app) override;
    void handleEvent(const sf::Event&, GameApp&) override;
    void update(float dt, GameApp& app) override;
    void draw(sf::RenderWindow& window, GameApp& app) const override;
    const char* name() const override { return "CharSelectState"; }

private:
    bool newGame_;
    int  charP1_   = 0;
    int  charP2_   = 1;
    bool multi_    = false;
    int  cursor_   = 0;        // 0 = mode, 1 = P1, 2 = P2
};
