#pragma once

#include "AppState.h"
#include "../ui/Menu.h"

class MenuState : public AppState {
public:
    void onEnter(GameApp& app) override;
    void handleEvent(const sf::Event&, GameApp&) override;
    void update(float dt, GameApp& app) override;
    void draw(sf::RenderWindow& window, GameApp& app) const override;
    const char* name() const override { return "MenuState"; }

private:
    Menu menu_;
};
