#include "GameApp.h"

#include <ctime>
#include "Constants.h"
#include "../states/AppState.h"
#include "../util/Rng.h"
#include "../util/SpriteSheet.h"

GameApp::GameApp()
    : window_(sf::VideoMode({ constants::WINDOW_W, constants::WINDOW_H }), "Snow Bros")
    , audio_(assets_)
{
    window_.setFramerateLimit(constants::RENDER_FPS_CAP);
    Rng::seed(static_cast<unsigned>(std::time(nullptr)));
    session_.load();
    levels_.scan(constants::LEVELS_DIR);
    SpriteSheet::instance().loadAll("data/sprites");
}

GameApp::~GameApp() {
    delete current_;
    delete paused_;
    delete nextState_;
}

void GameApp::requestState(AppState* next) {
    delete nextState_;          // queued-but-unprocessed state from earlier this frame
    nextState_ = next;
    pending_   = Pending::Replace;
}

void GameApp::pushOverlay(AppState* overlay) {
    delete nextState_;
    nextState_ = overlay;
    pending_   = Pending::PushOverlay;
}

void GameApp::popOverlay() {
    pending_ = Pending::PopOverlay;
}

void GameApp::quit() { running_ = false; }

void GameApp::applyPendingStateChange() {
    switch (pending_) {
        case Pending::None: return;

        case Pending::Replace: {
            if (current_) { current_->onExit(*this); delete current_; }
            if (paused_)  { delete paused_; paused_ = nullptr; }
            current_ = nextState_;
            nextState_ = nullptr;
            if (current_) current_->onEnter(*this);
            break;
        }
        case Pending::PushOverlay: {
            if (current_) current_->onPause(*this);
            paused_ = current_;
            current_ = nextState_;
            nextState_ = nullptr;
            if (current_) current_->onEnter(*this);
            break;
        }
        case Pending::PopOverlay: {
            if (current_) { current_->onExit(*this); delete current_; }
            current_ = paused_;
            paused_ = nullptr;
            if (current_) current_->onResume(*this);
            break;
        }
    }
    pending_ = Pending::None;
}

int GameApp::run() {
    sf::Clock clock;
    double accumulator = 0.0;

    while (running_ && window_.isOpen()) {
        // ---------- event pump ----------
        input_.beginFrame();
        while (const auto event = window_.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                running_ = false;
                break;
            }
            if (const auto* k = event->getIf<sf::Event::KeyPressed>()) {
                // Global debug toggles; states cannot intercept these.
                if (k->code == sf::Keyboard::Key::F1) debugFull_     = !debugFull_;
                if (k->code == sf::Keyboard::Key::H)  debugHitboxes_ = !debugHitboxes_;
            }
            input_.onEvent(*event);
            if (current_) current_->handleEvent(*event, *this);
        }

        // ---------- fixed-timestep simulation ----------
        double frame = clock.restart().asSeconds();
        if (frame > constants::MAX_FRAME) frame = constants::MAX_FRAME;
        accumulator += frame;
        while (accumulator >= constants::SIM_STEP) {
            if (current_) current_->update(static_cast<float>(constants::SIM_STEP), *this);
            accumulator -= constants::SIM_STEP;
        }
        applyPendingStateChange();

        // ---------- render ----------
        window_.clear(sf::Color(20, 24, 40));
        if (current_) current_->draw(window_, *this);
        window_.display();
    }
    return 0;
}
