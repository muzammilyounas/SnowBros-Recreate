#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/Event.hpp>

class GameApp;

// Abstract base for every full-screen application state — menus, gameplay,
// pause overlay, shop, leaderboard, etc. GameApp drives a state machine that
// holds at most one current state and one optional overlay (pause/star
// picker) which suspends the active state without destroying it.
//
// State lifecycle:
//   onEnter   — called once when the state becomes current.
//   handleEvent — called for every SFML event delivered while current.
//   update    — called once per fixed-timestep tick.
//   draw      — called once per render frame; should not mutate state.
//   onExit    — called once just before the state is destroyed or paused.
class AppState {
public:
    virtual ~AppState() = default;

    virtual void onEnter (GameApp&) {}
    virtual void onExit  (GameApp&) {}
    virtual void onPause (GameApp&) {}
    virtual void onResume(GameApp&) {}

    virtual void handleEvent(const sf::Event&, GameApp&) {}
    virtual void update(float dt, GameApp&) = 0;
    virtual void draw(sf::RenderWindow& window, GameApp& app) const = 0;

    virtual const char* name() const = 0;
};
