#pragma once

#include "AppState.h"
#include "../levels/World.h"
#include "../levels/LevelConfig.h"
#include "../ui/Hud.h"

// PlayState — drives the active level. Loads LevelConfig via LevelLoader,
// builds the World, ticks it each frame, and advances on level clear.
class PlayState : public AppState {
public:
    explicit PlayState(bool newGame = true);
    ~PlayState() override;

    void onEnter(GameApp& app) override;
    void onResume(GameApp& app) override;
    void handleEvent(const sf::Event&, GameApp&) override;
    void update(float dt, GameApp& app) override;
    void draw(sf::RenderWindow& window, GameApp& app) const override;
    const char* name() const override { return "PlayState"; }

private:
    void loadLevel(GameApp& app, int oneBased);
    void onLevelComplete(GameApp& app);
    void drawFallbackBackground(sf::RenderWindow& window) const;

    World*  world_      = nullptr;
    int     level_      = 1;
    int     starLevel_  = -1;
    int     bonusA_     = -1;
    int     bonusB_     = -1;
    bool    starSpawned_ = false;
    float   bonusRainTimer_ = 0.f;
    bool    bonusActive_ = false;
    bool    newGame_;
    Hud     hud_;
    LevelConfig currentLevelConfig_;
};
