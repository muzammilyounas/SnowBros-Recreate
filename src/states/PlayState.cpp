#include "PlayState.h"

#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include "PauseState.h"
#include "LevelCompleteState.h"
#include "GameOverState.h"
#include "StarPickerState.h"
#include "../core/GameApp.h"
#include "../core/Constants.h"
#include "../core/AssetManager.h"
#include "../entities/Platform.h"
#include "../entities/Player.h"
#include "../entities/InputBinding.h"
#include "../entities/enemies/EnemyFactory.h"
#include "../entities/enemies/ColorVariant.h"
#include "../entities/enemies/bosses/Mogera.h"
#include "../entities/enemies/bosses/Gamakichi.h"
#include "../entities/pickups/Pickups.h"
#include "../levels/LevelConfig.h"
#include "../levels/LevelLoader.h"
#include "../levels/LevelRegistry.h"
#include "../util/Rng.h"

PlayState::PlayState(bool newGame) : newGame_(newGame), currentLevelConfig_() {}
PlayState::~PlayState() { delete world_; }

void PlayState::onEnter(GameApp& app) {
    auto* prog = app.session().progress().findOrCreate(app.session().userId());
    if (newGame_) {
        prog->currentLevel    = 1;
        prog->livesRemaining  = constants::STARTING_LIVES;
        prog->gemCount        = 0;
        // highScore preserved
    }
    level_ = prog->currentLevel;
    if (level_ < 1) level_ = 1;
    if (app.levels().count() == 0) {
        // Fallback if no level files present.
        loadLevel(app, 1);
        return;
    }
    if (level_ > int(app.levels().count())) level_ = int(app.levels().count());

    // Pick star + bonus levels for this playthrough among non-boss levels.
    int total = int(app.levels().count());
    DynArray<int> nonBoss;
    for (int i = 1; i <= total; ++i) {
        if (i != 5 && i != 10) nonBoss.push(i);
    }
    if (nonBoss.size() >= 3) {
        starLevel_ = nonBoss[Rng::intRange(0, int(nonBoss.size() - 1))];
        do { bonusA_ = nonBoss[Rng::intRange(0, int(nonBoss.size() - 1))]; } while (bonusA_ == starLevel_);
        do { bonusB_ = nonBoss[Rng::intRange(0, int(nonBoss.size() - 1))]; } while (bonusB_ == starLevel_ || bonusB_ == bonusA_);
    }

    loadLevel(app, level_);
}

void PlayState::onResume(GameApp& app) { (void)app; }

void PlayState::loadLevel(GameApp& app, int oneBased) {
    delete world_;
    world_ = new World(app);
    starSpawned_   = false;
    bonusRainTimer_= 0.f;
    bonusActive_   = false;

    LevelConfig cfg;
    if (app.levels().count() >= std::size_t(oneBased) && oneBased >= 1) {
        LevelLoader::loadFromFile(app.levels().path(oneBased - 1), cfg);
    }
    cfg.number = oneBased;
    
    // Store config for rendering in draw()
    currentLevelConfig_ = cfg;

    // Music swap.
    if (!cfg.music.empty()) app.audio().playMusic(cfg.music);
    else app.audio().playMusic((oneBased == 5 || oneBased == 10) ? "final_boss_snow_bros.ogg" : "snow_bros_level.ogg");

    // Default platform if nothing was specified.
    if (cfg.platforms.size() == 0) {
        world_->addPlatform(new Platform(20.f, 510.f, 760.f, 30.f));
        world_->addPlatform(new Platform(120.f, 400.f, 200.f, 20.f));
        world_->addPlatform(new Platform(480.f, 400.f, 200.f, 20.f));
        world_->addPlatform(new Platform(180.f, 290.f, 440.f, 20.f));
        world_->addPlatform(new Platform(280.f, 180.f, 240.f, 20.f));
    } else {
        for (std::size_t i = 0; i < cfg.platforms.size(); ++i) {
            auto& d = cfg.platforms[i];
            world_->addPlatform(new Platform(d.x, d.y, d.w, d.h));
        }
    }

    // Spawn enemies.
    ColorVariant defaultVariant = variantForLevel(oneBased);
    for (std::size_t i = 0; i < cfg.enemies.size(); ++i) {
        auto& d = cfg.enemies[i];
        ColorVariant v = (d.variant == ColorVariant::Red && oneBased > 5) ? defaultVariant : d.variant;
        Enemy* e = EnemyFactory::create(d.type, v, d.pos);
        if (e) world_->addEnemy(e);
    }

    // Boss?
    if (cfg.boss == "mogera") {
        Mogera* m = new Mogera();
        m->setPosition({ constants::PLAY_W * 0.5f - 48.f, 80.f });
        world_->setBoss(m);
    } else if (cfg.boss == "gamakichi") {
        Gamakichi* g = new Gamakichi();
        g->setPosition({ constants::PLAY_W * 0.5f - 70.f, 60.f });
        world_->setBoss(g);
    } else if (oneBased == 5) {
        Mogera* m = new Mogera();
        m->setPosition({ constants::PLAY_W * 0.5f - 48.f, 80.f });
        world_->setBoss(m);
    } else if (oneBased == 10) {
        Gamakichi* g = new Gamakichi();
        g->setPosition({ constants::PLAY_W * 0.5f - 70.f, 60.f });
        world_->setBoss(g);
    }

    // Players.
    auto& sess = app.session();
    auto* prog = sess.progress().findOrCreate(sess.userId());
    Player* p1 = new Player(keyboardP1(), sess.characterIdP1(), { 80.f, 60.f });
    p1->stats().lives = prog->livesRemaining > 0 ? prog->livesRemaining : constants::STARTING_LIVES;
    p1->stats().gems  = prog->gemCount;
    p1->stats().highScore = prog->highScore;
    world_->addPlayer(p1);

    if (sess.isMultiplayer()) {
        Player* p2 = new Player(keyboardP2(), sess.characterIdP2(), { constants::PLAY_W - 110.f, 60.f });
        p2->stats().lives = prog->livesRemaining > 0 ? prog->livesRemaining : constants::STARTING_LIVES;
        world_->addPlayer(p2);
    }

    // Spawn the star pickup (single, fixed location) on the chosen non-boss level.
    if (oneBased == starLevel_) {
        world_->addPickup(new StarBonus({ constants::PLAY_W * 0.5f - 10.f, 100.f }));
    }
}

void PlayState::handleEvent(const sf::Event& event, GameApp& app) {
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Escape || k->code == sf::Keyboard::Key::P) {
            app.pushOverlay(new PauseState());
        }
    }
}

void PlayState::update(float dt, GameApp& app) {
    if (!world_) return;

    world_->update(dt);

    // Star bonus pickup → push StarPickerState overlay.
    if (Player* who = world_->consumeStarPickerRequest()) {
        app.pushOverlay(new StarPickerState(who));
        return;
    }

    // Bonus level: when cleared, spawn cash rain for 6s.
    bool bonusLevel = (level_ == bonusA_ || level_ == bonusB_);
    if (bonusLevel && world_->levelCleared() && !bonusActive_) {
        bonusActive_ = true;
        bonusRainTimer_ = 6.f;
        for (int i = 0; i < 12; ++i) {
            world_->spawnPickup(new CashBundle({ Rng::floatRange(40.f, constants::PLAY_W - 60.f), -float(i) * 30.f }));
        }
    }
    if (bonusActive_) {
        bonusRainTimer_ -= dt;
        if (bonusRainTimer_ <= 0.f) {
            onLevelComplete(app); return;
        }
    }

    // Level cleared (non-bonus path).
    if (!bonusActive_ && world_->levelCleared()) {
        onLevelComplete(app); return;
    }

    // All players out of lives → game over.
    bool anyAlive = false;
    for (std::size_t i = 0; i < world_->playerCount(); ++i) {
        if (world_->player(i)->stats().lives > 0) { anyAlive = true; break; }
    }
    if (!anyAlive) {
        // Submit leaderboard entry for the highest-scoring player.
        int bestScore = 0;
        for (std::size_t i = 0; i < world_->playerCount(); ++i) {
            int s = world_->player(i)->stats().score;
            if (s > bestScore) bestScore = s;
        }
        LeaderboardEntry e;
        e.userId       = app.session().userId();
        e.username     = app.session().username();
        e.score        = bestScore;
        e.levelReached = level_;
        app.session().leaderboard().submit(e);
        app.requestState(new GameOverState(bestScore, level_));
    }
}

void PlayState::onLevelComplete(GameApp& app) {
    int p1Score = world_->playerCount() > 0 ? world_->player(0)->stats().score : 0;
    int p1Gems  = world_->playerCount() > 0 ? world_->player(0)->stats().gems  : 0;
    int p1Lives = world_->playerCount() > 0 ? world_->player(0)->stats().lives : 0;

    auto* prog = app.session().progress().findOrCreate(app.session().userId());
    prog->currentLevel   = level_ + 1;
    prog->livesRemaining = p1Lives;
    prog->gemCount       = p1Gems;
    if (p1Score > prog->highScore) prog->highScore = p1Score;
    app.session().progress().upsert(*prog);

    if (level_ >= int(app.levels().count())) {
        // Game complete — show final score on game over screen.
        LeaderboardEntry e;
        e.userId       = app.session().userId();
        e.username     = app.session().username();
        e.score        = p1Score;
        e.levelReached = level_;
        app.session().leaderboard().submit(e);
        app.requestState(new GameOverState(p1Score, level_));
    } else {
        app.requestState(new LevelCompleteState(level_, p1Score, p1Gems));
    }
}

void PlayState::draw(sf::RenderWindow& window, GameApp& app) const {
    // Try to load and draw the background image if specified
    if (!currentLevelConfig_.background.empty()) {
        try {
            sf::Texture& bgTexture = app.assets().getTexture(currentLevelConfig_.background);
            sf::Sprite bgSprite(bgTexture);
            bgSprite.setPosition(0.f, 0.f);
            
            // Scale sprite to fit the play area if needed
            float scaleX = float(constants::WINDOW_W) / bgTexture.getSize().x;
            float scaleY = float(constants::PLAY_H) / bgTexture.getSize().y;
            bgSprite.setScale(scaleX, scaleY);
            
            window.draw(bgSprite);
        } catch (...) {
            // If image fails to load, fall back to colored background
            drawFallbackBackground(window);
        }
    } else {
        // No background image specified, use fallback colored background
        drawFallbackBackground(window);
    }

    if (world_) world_->draw(window);
    if (world_) hud_.draw(window, app, *world_, level_, int(app.levels().count()));
}

void PlayState::drawFallbackBackground(sf::RenderWindow& window) const {
    sf::RectangleShape bg({ float(constants::WINDOW_W), constants::PLAY_H });
    bg.setPosition({ 0.f, 0.f });
    sf::Color skies[5] = {
        sf::Color(45, 80, 130),
        sf::Color(35, 70, 110),
        sf::Color(20, 30, 70),
        sf::Color(80, 30, 60),
        sf::Color(120, 30, 30),
    };
    int idx = (level_ <= 1) ? 0 : (level_ <= 4 ? 1 : (level_ == 5 ? 2 : (level_ <= 9 ? 3 : 4)));
    bg.setFillColor(skies[idx]);
    window.draw(bg);
}
