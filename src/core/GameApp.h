#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include "AssetManager.h"
#include "InputManager.h"
#include "AudioManager.h"
#include "../db/Session.h"
#include "../levels/LevelRegistry.h"

class AppState;

// GameApp owns the OS window, the asset / input / audio managers, and the
// state-machine pointers. main() simply constructs one and calls run().
//
// Pause-overlay semantics: pushOverlay() suspends the current state by
// stashing it in paused_. popOverlay() restores it. Only one level of
// overlay is supported, which is enough for Pause / StarPicker / Shop —
// the gameplay stack never goes deeper than that.
//
// State changes take effect at end-of-frame to avoid the pitfall where a
// state deletes itself while still inside its update().
class GameApp {
public:
    GameApp();
    ~GameApp();

    GameApp(const GameApp&)            = delete;
    GameApp& operator=(const GameApp&) = delete;

    int run();

    // Replace the active state. The old state is deleted next frame.
    void requestState(AppState* next);

    // Push `overlay` on top of the active state without deleting the active.
    // Calling popOverlay() later restores the active state. Calling
    // requestState() while an overlay is active replaces the overlay too.
    void pushOverlay(AppState* overlay);
    void popOverlay();

    void quit();

    AssetManager&     assets()  { return assets_; }
    InputManager&     input()   { return input_; }
    AudioManager&     audio()   { return audio_; }
    sf::RenderWindow& window()  { return window_; }
    Session&          session() { return session_; }
    LevelRegistry&    levels()  { return levels_; }

    bool debugHitboxes() const { return debugHitboxes_; }
    bool debugFull()     const { return debugFull_; }

private:
    void applyPendingStateChange();

    sf::RenderWindow window_;
    AssetManager     assets_;
    InputManager     input_;
    AudioManager     audio_;
    Session          session_;
    LevelRegistry    levels_;

    AppState* current_   = nullptr;
    AppState* paused_    = nullptr;     // active when an overlay covers it
    AppState* nextState_ = nullptr;     // queued requestState target
    enum class Pending { None, Replace, PushOverlay, PopOverlay };
    Pending   pending_   = Pending::None;

    bool running_        = true;
    bool debugHitboxes_  = false;
    bool debugFull_      = false;
};
