#pragma once

#include "AppState.h"

class Player;

// StarPickerState — overlay shown when a player collects the level Star
// pickup. Three random power-ups are presented; the picker chooses one and
// it is applied immediately to the requesting player.
class StarPickerState : public AppState {
public:
    explicit StarPickerState(Player* recipient);

    void onEnter(GameApp& app) override;
    void handleEvent(const sf::Event&, GameApp&) override;
    void update(float dt, GameApp& app) override;
    void draw(sf::RenderWindow& window, GameApp& app) const override;
    const char* name() const override { return "StarPickerState"; }

private:
    Player* recipient_;
    int     options_[3] = { 0, 1, 2 };
    int     cursor_     = 0;
};
