# Snow Bros — Complete Project Reference

> A single-document map of the entire codebase. Drop this into any LLM and it
> will know what every file does, where every system lives, and how the
> pieces fit together.

**Project**: CS1004 OOP Semester Project, Spring 2026
**Original game**: *Snow Bros* (Toaplan, 1990)
**Stack**: C++17, SFML 3.0.2, MSYS2 UCRT64 g++, Windows 11
**Project root**: `c:\Users\hp\Desktop\SnowBros\`
**Built executable**: `SnowBros.exe` (~515 KB)

---

## Table of Contents

1. [Quick Start](#1-quick-start)
2. [Top-Level Layout](#2-top-level-layout)
3. [Build System](#3-build-system)
4. [The 60 Hz Game Loop](#4-the-60-hz-game-loop)
5. [Application State Machine (12 States)](#5-application-state-machine-12-states)
6. [Entity System](#6-entity-system)
7. [Snowball Mechanics (Strategy Pattern)](#7-snowball-mechanics-strategy-pattern)
8. [Enemy Hierarchy (Factory Pattern)](#8-enemy-hierarchy-factory-pattern)
9. [Bosses (State Pattern for Phases)](#9-bosses-state-pattern-for-phases)
10. [Pickups & Power-Up System](#10-pickups--power-up-system)
11. [Level System](#11-level-system)
12. [Database & Authentication](#12-database--authentication)
13. [HUD & UI](#13-hud--ui)
14. [Sprite Sheets & Animation](#14-sprite-sheets--animation)
15. [Audio](#15-audio)
16. [Utility Layer (No-STL-Containers Reqd)](#16-utility-layer)
17. [The 10 Levels](#17-the-10-levels)
18. [Controls](#18-controls)
19. [Data Files](#19-data-files)
20. [Asset Files](#20-asset-files)
21. [File-by-File Index](#21-file-by-file-index)
22. [Design Patterns Used](#22-design-patterns-used)
23. [OOP Pillar Map](#23-oop-pillar-map)
24. [Course Constraints](#24-course-constraints)
25. [Adding a Level](#25-adding-a-level)
26. [Adding an Enemy](#26-adding-an-enemy)
27. [Glossary](#27-glossary)

---

## 1. Quick Start

```powershell
# Build
.\build.ps1

# Run
.\SnowBros.exe
```

Default flow: **Main Menu → Login/Register → Menu → New Game → Character Select → Level 1**.

---

## 2. Top-Level Layout

```
SnowBros/
├── build.ps1               PRIMARY build (PowerShell + g++ direct)
├── build.sh                Bash variant (use on Linux/MSYS2 shell)
├── Makefile                make-based build (alternate)
├── CMakeLists.txt          cmake-based build (alternate)
├── README.md               High-level user-facing readme
├── SnowBros.exe            Built executable
│
├── src/                    All C++ source — see §21 for file-by-file
├── assets/                 Runtime assets (PNG, OGG, TTF)
├── data/                   Persistent data + level definitions
├── tools/                  Build-time helper scripts
├── docs/                   Design docs, this reference, UML
└── SnowBrosAssets/         Original asset deliverable (un-edited copy)
```

---

## 3. Build System

| Path | Purpose |
|---|---|
| `build.ps1` | **Primary build for this dev environment.** Globs every `src/**/*.cpp`, invokes `C:\msys64\ucrt64\bin\g++.exe` with `-std=c++17 -O2 -Wall -Wextra -Wpedantic -Isrc`, links `sfml-graphics`, `sfml-window`, `sfml-audio`, `sfml-system`. Captures g++ stderr into `build.err` (PowerShell otherwise raises every warning as a NativeCommandError). |
| `build.sh` | Bash equivalent. Note: the Claude Code tool sandbox blocks g++ launches via bash on this Windows host — use PowerShell. |
| `Makefile` | `make` build for Unix-style toolchains. |
| `CMakeLists.txt` | CMake build, requires `find_package(SFML 3 …)`. |

The build pulls **every `.cpp` under `src/` recursively**, so adding a new file requires no build-script change.

---

## 4. The 60 Hz Game Loop

Lives in [src/core/GameApp.cpp](../src/core/GameApp.cpp) — the heart of the engine.

```
while (running && window.isOpen())
    input.beginFrame()
    while (event = window.pollEvent())
        if event is Closed              → running = false
        if event is KeyPressed F1       → toggle full debug overlay
        if event is KeyPressed H        → toggle hitbox overlay
        input.onEvent(event)
        current_state.handleEvent(event)

    accumulator += clock.restart()
    while accumulator >= 1/60s
        current_state.update(1/60s)
        accumulator -= 1/60s

    applyPendingStateChange()       ← state swap deferred to end of frame
    window.clear()
    current_state.draw(window, *this)
    window.display()
```

**Fixed-timestep accumulator** (`SIM_STEP = 1.0/60.0`) means physics runs at exactly 60 Hz regardless of render rate. Render is capped at 60 fps via `setFramerateLimit(60)`.

**State transitions are queued** and applied at the end of the frame so a state can call `app.requestState(new MenuState())` from inside its `update()` without invalidating its own `this` pointer.

**Two-pointer overlay system**: `current_` is the active state, `paused_` is set when an overlay (Pause / Shop / Settings / Star picker) is pushed. `popOverlay()` restores `paused_`.

---

## 5. Application State Machine (12 States)

Every full-screen "screen" is an `AppState` subclass. See [src/states/AppState.h](../src/states/AppState.h) for the abstract interface.

```
AppState (abstract)
├── MenuState              Title screen, top-level menu
├── LoginState             Username/password entry, Tab to switch fields
├── CharSelectState        1P/2P toggle + character chooser
├── PlayState              The actual game — owns a World
├── PauseState             Overlay over PlayState
├── ShopState              Spend gems on power-ups (overlay)
├── SettingsState          Volume / mute (overlay)
├── StarPickerState        3-choice power-up overlay (star bonus)
├── LevelCompleteState     Score/gem summary between levels
├── GameOverState          Final score on death
└── LeaderboardState       Top-10 from data/leaderboard.txt
```

State transitions:
- `MenuState` → `LoginState` (if logged out) → back to `MenuState` on success
- `MenuState` → `CharSelectState(newGame=true|false)` → `PlayState`
- `PlayState` → push `PauseState` (Esc / P) → resume back into PlayState
- `PauseState` → push `ShopState` / `SettingsState` overlay
- `PlayState` → push `StarPickerState` when star bonus picked up
- `PlayState` → `LevelCompleteState` → `PlayState` (next level)
- Any → `GameOverState` → `MenuState`
- `MenuState` → `LeaderboardState` → `MenuState`

Each state file has both `.h` (declaration) and `.cpp` (implementation). All under [src/states/](../src/states/).

---

## 6. Entity System

Defined in [src/entities/Entity.h](../src/entities/Entity.h). Abstract base for every dynamic in-game object.

```cpp
class Entity {
    Vec2 pos_, vel_;          // top-left position, velocity (px/s)
    bool alive_ = true;
public:
    virtual void   update(float dt, World& world) = 0;
    virtual void   draw(sf::RenderWindow&, bool debugHitboxes, bool debugFull) const = 0;
    virtual HitBox hitbox() const = 0;
    virtual const char* typeName() const = 0;
    void setPosition(Vec2 p) { pos_ = p; }
    void setVelocity(Vec2 v) { vel_ = v; }
    void kill() { alive_ = false; }
};
```

**Direct concrete subclasses of Entity:**
- `Player` — composition root (Stats + InputBinding + SnowballLauncher + PowerUpController + Animator)
- `Platform` — static AABB
- `Snowball` — strategy state machine
- `Enemy` (abstract → ground/aerial/boss branches)
- `Pickup` (abstract → 8 concrete pickups)
- `Projectile` (abstract → Knife, Rocket)

**Coordinate convention**: `pos_` is the top-left corner of the visual bounding box. The `hitbox()` may be smaller than the visual sprite (the spec calls out that hitboxes are separate from sprites).

---

## 7. Snowball Mechanics (Strategy Pattern)

The snowball is the central weapon. It runs a state machine where each state is its own class — this is one of the three required design patterns.

```
SnowballState (Strategy interface — src/entities/snowball/SnowballState.h)
├── FlyingState         Travels horizontally; wraps screen edges; encases on enemy contact
├── EncasingState       Glued to enemy; encase progress bar fills 0→1 over 0.5s
├── EncasedRestingState Inert kickable ball; player walks into it → kick
├── RollingState        Physics ball; kills enemies on contact; chain bonus +10%/enemy
└── BreakingFreeState   Shake-free animation when left too long uncollected
```

Files:
- [src/entities/snowball/Snowball.h](../src/entities/snowball/Snowball.h) — owner class, holds `SnowballState* state_`
- [src/entities/snowball/Snowball.cpp](../src/entities/snowball/Snowball.cpp) — drawing + accessor mutators
- [src/entities/snowball/SnowballState.h](../src/entities/snowball/SnowballState.h) — abstract interface
- [src/entities/snowball/SnowballStates.h](../src/entities/snowball/SnowballStates.h) + .cpp — five concrete state classes

State transitions (in `SnowballStates.cpp`):
- `Flying.update`: hits enemy → `Encasing` if 1-hit-encase active, else also `Encasing`; misses → `kill()` after distance budget
- `Encasing.update`: timer expires → `EncasedResting`
- `EncasedResting.update`: player overlap → kick → `Rolling`; timer expires → `BreakingFree`
- `Rolling.update`: hits enemy → kill+chain++; stops moving → back to `EncasedResting`; hits wall → `kill()`
- `BreakingFree.update`: marks self dead; encased enemy resumes its base AI

**Throwing** is initiated from [SnowballLauncher::throwFrom](../src/entities/SnowballLauncher.cpp) — checks cooldown, computes spawn origin from player facing direction, gets distance budget from Player stats, calls `world.spawnSnowball(new Snowball(...))`.

---

## 8. Enemy Hierarchy (Factory Pattern)

```
Entity
└── Enemy (abstract)                    src/entities/enemies/Enemy.h
    │  • encase progress
    │  • variant stats (Red/Green/Blue/Purple speed and HP scaling)
    │  • virtual sheetName(), idleFrameIndex(), walkStartIndex(), encasedFrameIndex()
    │
    ├── GroundEnemy (abstract)          src/entities/enemies/GroundEnemy.h
    │   │  • patrols horizontally + edge-detect → turn around
    │   │
    │   ├── Botom                       Two-hit encase, random walk
    │   ├── Iceberg                     CUSTOM creativity-bonus enemy
    │   │                               One-hit encase; on encase splits
    │   │                               into 2 Botoms (mutates the World)
    │   └── MogeraChild                 Spawned by Mogera; walks straight
    │                                   without edge-turn; dies on wall
    │
    ├── AerialEnemy (abstract)          src/entities/enemies/AerialEnemy.h
    │   │  • cycles ground-patrol ↔ flight phases
    │   │
    │   ├── FlyingFoogaFoog             Periodic flight in 8 directions
    │   └── Tornado                     Variable jump speeds + knife throw
    │                                   Inheritance depth: Tornado→FFF→
    │                                   AerialEnemy→Enemy = 4
    │
    └── Boss (abstract)                 src/entities/enemies/bosses/Boss.h
        │  • HP bar, BossPhase* phase_, damage(), onDefeated(world) drops gems
        │
        ├── Mogera                      Level 5 boss
        └── Gamakichi                   Level 10 final boss
```

**EnemyFactory** ([src/entities/enemies/EnemyFactory.h](../src/entities/enemies/EnemyFactory.h)) is the single place in the codebase that knows concrete enemy types. `LevelLoader` parses a string from a level file → `EnemyFactory::create(typeName, variant, pos)` → returns `Enemy*`. This is the **Factory pattern** instance.

**Color variants** ([src/entities/enemies/ColorVariant.h](../src/entities/enemies/ColorVariant.h)):

| Variant | Speed × | Encase hits | Projectile speed × | Levels |
|---|---|---|---|---|
| Red    | 1.00 | base   | 1.00 | 1–5  |
| Green  | 1.25 | base+1 | 1.20 | 6–7  |
| Blue   | 1.50 | base+2 | 1.30 | 7–8  |
| Purple | 1.75 | base+3 | 1.50 | 8–9  |

`variantForLevel(int n)` in `ColorVariant.h` does the level→variant mapping.

---

## 9. Bosses (State Pattern for Phases)

```cpp
class BossPhase {                       // src/entities/enemies/bosses/BossPhase.h
    virtual void onEnter(Boss&);
    virtual void update(Boss&, float dt, World&) = 0;
    virtual void onExit(Boss&);
    virtual const char* name() const = 0;
};
```

This is the **State pattern** instance. Each boss owns a `BossPhase*` and delegates `aiUpdate()` to it. Phase transitions are triggered by HP thresholds.

### Mogera (Level 5)

File: [src/entities/enemies/bosses/Mogera.cpp](../src/entities/enemies/bosses/Mogera.cpp)

Phases:
- `MogeraIdlePhase` — wait `duration_` seconds (1.6s normal, 0.8s after HP < 50%)
- `MogeraSpawnPhase` — spawn one MogeraChild with random horizontal velocity, then back to Idle

Stats: `maxHp=16`, drops 200 gems + 5000 score per surviving player.

### Gamakichi (Level 10)

File: [src/entities/enemies/bosses/Gamakichi.cpp](../src/entities/enemies/bosses/Gamakichi.cpp)

Phases:
- `GamakichiPhase1` (HP 100→66%): one rocket every 2.0s
- `GamakichiPhase2` (HP 66→33%): alternating dual-arm rockets every 1.2s
- `GamakichiPhase3` (HP 33→0%): three-rocket spread + MogeraChild minion every 0.8s

Stats: `maxHp=24`, drops 500 gems + 10000 score per surviving player.

Phase transitions live in `Gamakichi::aiUpdate` overriding `Boss::aiUpdate`, checking `hp_` against thresholds and calling `setPhase(...)`.

---

## 10. Pickups & Power-Up System

```
Pickup (abstract)                       src/entities/pickups/Pickup.h
│  • float-down with reduced gravity, land on platforms
│  • collected on overlap with player
│  • Items.png frame index per subclass
│
├── GemPickup           +1 gem                                       Items.png frame 6
├── ExtraLife           +1 life                                       Items.png frame 8
├── SpeedBoost          15s (or 30s from shop) speedMul = 1.5         Items.png frame 4
├── SnowballPowerUp     1-hit encase till level end                   Items.png frame 1
├── DistanceUp          full-screen-wrap snowball till level end      Items.png frame 5
├── BalloonMode         10s (or 30s from shop) float + invuln         Items.png frame 11
├── StarBonus           opens 3-choice StarPickerState overlay        Items.png frame 14
└── CashBundle          +1000 score, +10 gems (bonus level rain)      Items.png frame 0
```

All in [src/entities/pickups/Pickups.h](../src/entities/pickups/Pickups.h) + [.cpp](../src/entities/pickups/Pickups.cpp).

**PowerUpController** ([src/entities/PowerUpController.h](../src/entities/PowerUpController.h)) — per-Player container of timed effects (`speed_`, `balloon_`). `tick(dt, owner)` decrements timers and updates `Player::stats().speedMul`.

**Drop rules** (in [World::requestPickupOnEnemyDeath](../src/levels/World.cpp)):
- 30% → GemPickup
- 10% → random one of {SpeedBoost, SnowballPowerUp, DistanceUp, BalloonMode}
- 2%  → ExtraLife

**Star bonus** — One non-boss level per playthrough (chosen at game start in [PlayState::onEnter](../src/states/PlayState.cpp)) spawns a `StarBonus` pickup at `(PLAY_W*0.5 - 10, 100)`. On collect, `World::requestStarPicker(player)` queues a request that PlayState consumes next frame to push `StarPickerState`.

**Bonus levels** — Two random non-boss, non-star levels are designated bonus levels at game start. On level clear, `PlayState::update` spawns 12 `CashBundle` pickups falling from random x positions; collection window is 6s.

**Shop** — accessible via `PauseState` → `ShopState`. Spends gems from `ProgressDb`:
| Item | Cost |
|---|---|
| Extra Life | 50 |
| Speed Boost (30s) | 20 |
| Snowball Power (level) | 30 |
| Distance Increase (level) | 25 |
| Balloon Mode (30s) | 35 |

---

## 11. Level System

**Data-driven**. Level files live in `data/levels/level_NN.txt`. The number of levels is whatever is on disk — there is **no `MAX_LEVELS` constant in code**, satisfying the spec's scalability requirement.

### Files

| File | Role |
|---|---|
| [src/levels/LevelConfig.h](../src/levels/LevelConfig.h) | POD struct: theme, music, gravity, boss, platforms, enemies |
| [src/levels/LevelLoader.h](../src/levels/LevelLoader.h)/.cpp | Parses one `level_NN.txt` into a `LevelConfig` |
| [src/levels/LevelRegistry.h](../src/levels/LevelRegistry.h)/.cpp | At startup, globs `data/levels/level_*.txt` lexicographically — gives us `count()` and `path(i)` |
| [src/levels/World.h](../src/levels/World.h)/.cpp | Per-level live container — owns platforms, players, enemies, projectiles, snowballs, pickups + spawn queues |

### Level file format

```
# level_NN.txt
theme=ice_cave
background=
music=snow_bros_level.ogg
gravity=1500
boss=none                    ; or "mogera" or "gamakichi"
platforms=N
<x> <y> <w> <h>              ; N lines of platform rectangles
enemies=M
<type> <variant> <x> <y>     ; M lines of enemy spawns
```

Type names recognised by `EnemyFactory::create`:
`botom`, `flyingfoogafoog` (or `flying`, `fooga`), `tornado`, `iceberg`, `mogera`, `gamakichi`.
Variants: `red`, `green`, `blue`, `purple` (case-insensitive).

### World

`World` aggregates everything. PlayState owns one World per level.

- `OwningArray<Platform> platforms_`
- `OwningArray<Player> players_` (size 1 in solo, 2 in co-op)
- `OwningArray<Enemy> enemies_`
- `OwningArray<Projectile> projectiles_`
- `OwningArray<Snowball> snowballs_`
- `OwningArray<Pickup> pickups_`
- 4 pending-spawn queues — entities spawned during iteration are flushed at end of `World::update`

Per-frame order in `World::update(dt)`:
1. Update each Player
2. Update each Enemy (snapshot size first so spawns added during iteration aren't double-stepped)
3. Update each Projectile + collide vs players
4. Update each Snowball (drives Strategy state machine)
5. Update each Pickup (gravity + collect)
6. Sweep player↔enemy direct collisions for damage
7. `flushSpawns()` — moves pending arrays into live arrays
8. `purgeDead()` — destroys all `alive_=false` entities

`World::moveAndCollide(entity, dt)` is the central per-axis sweep used by Player + Enemy: apply x velocity → resolve vs platforms → apply y velocity → resolve vs platforms → clamp to play area → notify Player about onGround.

---

## 12. Database & Authentication

All persistence is plain-text **pipe-delimited** files. Designed to be `cat`-able during demo.

| File | Records |
|---|---|
| `data/users.txt`        | `user_id\|username\|password_hash\|salt\|email\|created_at` |
| `data/progress.txt`     | `user_id\|current_level\|lives_remaining\|gem_count\|high_score\|last_updated` |
| `data/leaderboard.txt`  | `entry_id\|user_id\|username\|score\|level_reached\|recorded_at` |

### DB Layer Files

| File | Role |
|---|---|
| [src/db/UserRecord.h](../src/db/UserRecord.h) | POD structs: `UserRecord`, `ProgressRecord`, `LeaderboardEntry` |
| [src/db/UserDb.h](../src/db/UserDb.h)/.cpp | Register/login, linear-scan-by-username |
| [src/db/ProgressDb.h](../src/db/ProgressDb.h)/.cpp | `findOrCreate(userId)`, `upsert(record)` |
| [src/db/LeaderboardDb.h](../src/db/LeaderboardDb.h)/.cpp | Insertion-sorted top-N on submit |
| [src/db/Session.h](../src/db/Session.h)/.cpp | Aggregates all three; cached current user |

### Authentication

- Username: 3–20 chars, alnum + underscore
- Password: 6–64 chars, no `|`
- Hash: **FNV-1a + 16-byte salt + 10 000 rounds** (see [src/util/Hash.cpp](../src/util/Hash.cpp))
- Demo-grade only — comment in `Hash.h` says "production must use bcrypt/argon2"
- Constant-time string compare in `secureEquals`

---

## 13. HUD & UI

### Hud

[src/ui/Hud.h](../src/ui/Hud.h) + .cpp. Drawn by `PlayState::draw` over the playing field.

```
┌─────────────────────────────────────────────────────────┐
│ [game canvas — 800 × 540 play area]                     │
│                  ████████ BOSS HP ████████ (boss only)  │
├─────────────────────────────────────────────────────────┤
│ P1  Score 12300       LEVEL 3 / 10        P2  Score 8750│
│     Lives 3  Gems 47                          Lives 2   │
│     [Speed 12s]                              Gems 33    │
└─────────────────────────────────────────────────────────┘
```

In solo play, P2 column is hidden. `Hud::draw` reads `world.playerCount()` to decide layout.

### Menu helper

[src/ui/Menu.h](../src/ui/Menu.h) + .cpp — a generic vertical-list selector used by every menu state. Up/Down arrows move cursor, Enter fires the selection.

---

## 14. Sprite Sheets & Animation

This is the most recent system, wired up after the gameplay was complete.

### The pipeline

1. **Source**: 16 PNG sheets in `assets/images/`. All have transparent backgrounds.
2. **Auto-extractor**: [tools/extract_frames.ps1](../tools/extract_frames.ps1) — scans each PNG row-by-row for transparent gaps (≥3 px), then column-by-column inside each row band, writes one `data/sprites/<name>.frames` file per sheet (each line = `x y w h`). Also outputs `<name>.boxed.png` debug visualization with red rectangles + frame indices.
3. **Hand-corrected**: `Mogera.png` had its boss bodies merged by the extractor (no transparent gaps); `data/sprites/Mogera.frames` is hand-coded.
4. **Loader**: [src/util/SpriteSheet.h](../src/util/SpriteSheet.h)/.cpp — singleton registry, `loadAll("data/sprites")` called from `GameApp` constructor. Exposes `frame(sheetName, index) → sf::IntRect`.
5. **Animator**: [src/entities/Animator.h](../src/entities/Animator.h)/.cpp — flipbook helper. `addClip(name, frames, fps, loop)`, `play(name)`, `update(dt)`, `apply(sprite, flipHorizontal)`.

### Per-entity wiring

Each entity that has art declares a virtual `sheetName()` and overrides frame-index hooks:

```cpp
virtual const char* sheetName() const = 0;
virtual std::size_t idleFrameIndex()    const { return 0; }
virtual std::size_t walkStartIndex()    const { return 0; }
virtual std::size_t walkFrameCount()    const { return 4; }
virtual std::size_t encasedFrameIndex() const { return 0; }
```

`Enemy::initSprite(world)` is called lazily on the first `update()` — fetches the texture via `world.app().assets().getTexture(sheetName)`, builds `idle`/`walking`/`encased`/`trapped` clips from those indices, and `play("idle")`. Future updates choose a clip based on state and call `animator_.update(dt)`.

`Enemy::draw` calls `animator_.apply(*sprite_, !facingRight_)` (negative-width texture rect = horizontal flip), scales the sprite to `(hitbox.h + 6) / fh`, positions feet-aligned.

### Per-character sheet routing

| Class | Variant | Sheet |
|---|---|---|
| Player (characterId 0/Nick) | — | `Player_Blue.png` |
| Player (characterId 1/Tom) | — | `Player_Green.png` |
| Player (characterId 2/Frosty) | — | `Player_Yellow.png` |
| Player (characterId 3 reserved) | — | `Player_Red.png` |
| Botom | Red | `Botom_Pink.png` |
| Botom | Green | `Botom_Orange.png` |
| Botom | Blue/Purple | `Botom_Blue.png` |
| FlyingFoogaFoog | Red | `FlyingFoogaFoog_Red.png` |
| FlyingFoogaFoog | Green | `FlyingFoogaFoog_Orange.png` |
| FlyingFoogaFoog | Blue/Purple | `FlyingFoogaFoog_Blue.png` |
| Tornado | Red/Green | `Tornado_Red.png` |
| Tornado | Blue/Purple | `Tornado_Blue.png` |
| Iceberg | any | `Botom_Blue.png` (no iceberg art exists) |
| Mogera | — | `Mogera.png` |
| MogeraChild | — | `Mogera.png` (offset frames) |
| Gamakichi | — | `Gamakichi.png` |
| All Pickups | — | `Items.png` |

`Snowball` is rendered as `sf::CircleShape` (looks like a snowball already). `Knife` and `Rocket` are rendered as colored rectangles for now.

---

## 15. Audio

[src/core/AudioManager.h](../src/core/AudioManager.h)/.cpp.

- **SFX pool**: 8 `sf::Sound` voices, round-robin replacement when all busy. Backed by `sf::SoundBuffer` cached in `AssetManager`.
- **Music**: streamed via `sf::Music` from `AssetManager::getMusic`. `playMusic(name, looping)` no-ops if the same track is already playing.
- **Master volume**: 0–100 percent, applied uniformly to both pools.
- **Mute toggle**.

Music routing:
| Context | Track |
|---|---|
| Main menu / Login / CharSelect | `snow_bros_theme_01.ogg` |
| Standard levels (1–4, 6–9) | `snow_bros_level.ogg` |
| Boss levels (5, 10) | `final_boss_snow_bros.ogg` |
| Level complete | `snow_bros_theme_02.ogg` |

SFX wiring is currently minimal — calling `app.audio().playSfx("…")` works but few call sites hook it up. Easy follow-up.

---

## 16. Utility Layer

The course bans STL containers (`vector`, `map`, `list`, `stack`, `queue`, `algorithm`, `tuple`, `optional`, `variant`, …). Everything in [src/util/](../src/util/) is the in-house alternative.

| File | Role |
|---|---|
| [DynArray.h](../src/util/DynArray.h) | Templated dynamic array — the std::vector replacement. Rule-of-five, doubling growth, `swapRemove(i)` (O(1), unordered) and `shiftRemove(i)` (O(n), ordered). |
| [OwningArray.h](../src/util/OwningArray.h) | Wraps `DynArray<T*>`; calls `delete` on each element on `clear()` / dtor. Used by World for entity ownership. |
| [Vec2.h](../src/util/Vec2.h) | 2D float vector — `+`, `-`, `*scalar`, `length`, `normalized`. cmath only. |
| [HitBox.h](../src/util/HitBox.h) | Axis-aligned bounding box: `x, y, w, h`, `intersects()`, `centre()`, `right()`, `bottom()`. |
| [Rng.h](../src/util/Rng.h) | Wraps `cstdlib::rand()`. `intRange`, `floatRange`, `chancePercent`, `choice<T>`. |
| [StringHelp.h](../src/util/StringHelp.h)/.cpp | `split(s, delim)`, `trim`, `toLower`, `tryParseInt`, `tryParseFloat`, `startsWith`. No `<algorithm>`. |
| [FileIO.h](../src/util/FileIO.h)/.cpp | `readAllLines(path)`, `writeAllLines(path, lines)`, `exists(path)`, `listFiles(dir, prefix, suffix)` (Win32 `FindFirstFileA` for the level glob). |
| [Hash.h](../src/util/Hash.h)/.cpp | FNV-1a + per-user salt + 10 000 rounds. `passwordHash`, `makeSalt`, `secureEquals`. Demo-grade only. |
| [SpriteSheet.h](../src/util/SpriteSheet.h)/.cpp | Singleton frame-rect registry — see §14. |

---

## 17. The 10 Levels

Files in [data/levels/](../data/levels/).

| # | Theme | Boss | Notable enemies | Music |
|---|---|---|---|---|
| 1 | snowy_village | — | 4 Botoms (Red) | `snow_bros_level.ogg` |
| 2 | ice_cave | — | Botoms + 1 FlyingFoogaFoog | level |
| 3 | winter_forest | — | Botoms + FFF + Tornado + Iceberg | level |
| 4 | frozen_lake | — | 7 enemies, more Tornados | level |
| 5 | lair | **Mogera** | spawns MogeraChild minions | `final_boss_snow_bros.ogg` |
| 6 | volcanic | — | Green variants | level |
| 7 | haunted_castle | — | Green + Blue mix | level |
| 8 | alien_planet | — | Blue variants, 8 enemies | level |
| 9 | storm_clouds | — | Purple variants, 9 enemies | level |
| 10 | final_arena | **Gamakichi** | multi-phase artillery | `final_boss_snow_bros.ogg` |

Each file is editable plain text. Add `level_11.txt` and the game picks it up at next startup with no rebuild.

---

## 18. Controls

| Action | Player 1 | Player 2 |
|---|---|---|
| Move Left | `A` or Left Arrow | Numpad 4 |
| Move Right | `D` or Right Arrow | Numpad 6 |
| Jump | `W` or Up Arrow | Numpad 8 |
| Throw Snowball | `Space` | Numpad 0 |
| Pause | `Esc` or `P` | (shared) |
| Toggle Hitbox Debug | `H` | (global) |
| Toggle Full Debug | `F1` | (global) |

Bindings live in [src/entities/InputBinding.h](../src/entities/InputBinding.h) — `keyboardP1()` and `keyboardP2()` factory functions.

In-game menus: `Up`/`Down` to move cursor, `Enter` to confirm, `Esc` to back out. Login screen uses `Tab` to cycle fields and `Shift+Tab` to toggle Login↔Register.

---

## 19. Data Files

```
data/
├── users.txt                Auto-created on first registration. Pipe-delim user records.
├── progress.txt             Per-user save state (level / lives / gems).
├── leaderboard.txt          Top scores list, sorted desc.
├── settings_<userId>.txt    (Reserved; not yet written.) Per-user keybindings/audio.
│
├── levels/
│   └── level_01.txt … level_10.txt    Level definitions (see §11)
│
└── sprites/
    ├── *.frames             Auto-generated from extract_frames.ps1.
    │                        One per PNG. Each line: "x y w h".
    └── *.boxed.png          Debug visualisation — red rectangles around
                              detected sprites with frame indices.
```

---

## 20. Asset Files

```
assets/
├── images/
│   ├── Player_Blue.png        Nick (default character) animations
│   ├── Player_Green.png       Tom (faster movement)
│   ├── Player_Yellow.png      Frosty (longer snowball range)
│   ├── Player_Red.png         (reserved 4th character)
│   ├── Botom_Pink.png         Red-variant Botom — labeled with state names
│   ├── Botom_Orange.png       Green-variant Botom
│   ├── Botom_Blue.png         Blue/Purple-variant Botom (reused for Iceberg)
│   ├── FlyingFoogaFoog_Red.png    Red-variant FFF
│   ├── FlyingFoogaFoog_Orange.png Green-variant FFF
│   ├── FlyingFoogaFoog_Blue.png   Blue/Purple-variant FFF
│   ├── Tornado_Red.png        Red/Green-variant Tornado — has "Knife" frame
│   ├── Tornado_Blue.png       Blue/Purple-variant Tornado
│   ├── Mogera.png             Boss + MogeraChild minions
│   ├── Gamakichi.png          Final boss + rocket projectiles
│   ├── Items.png              Power-up / gem / star / cash icons
│   └── Nick.png               Master atlas (unused — duplicates per-char sheets)
├── fonts/
│   ├── game.ttf               Consolas (HUD numbers, UI body)
│   ├── arial.ttf              Arial fallback
│   └── Information.txt        Original brief on font usage
└── sounds/
    ├── snow_bros_theme_01.ogg     Main menu / character select
    ├── snow_bros_theme_02.ogg     Level complete jingle
    ├── snow_bros_level.ogg        Standard-level BGM
    └── final_boss_snow_bros.ogg   Boss-level BGM
```

Sprites credited to **`playgames189`** (per the embedded credit panel in `Botom_Pink.png`).

---

## 21. File-by-File Index

### Build & top-level

| File | Purpose |
|---|---|
| `build.ps1`             | Primary build (PowerShell + g++ direct) |
| `build.sh`              | Bash variant (use on real MSYS2 shell) |
| `Makefile`              | make-based build |
| `CMakeLists.txt`        | CMake-based build |
| `README.md`             | High-level user readme |
| `SnowBros.exe`          | Built executable |

### Tools

| File | Purpose |
|---|---|
| [tools/extract_frames.ps1](../tools/extract_frames.ps1) | Sprite-sheet bbox extractor. Scans alpha channels in `assets/images/*.png`, writes `data/sprites/*.frames` and `*.boxed.png` debug visualizations. |

### `src/main.cpp`
[src/main.cpp](../src/main.cpp) — entry point. Builds `GameApp`, requests `MenuState`, calls `app.run()`.

### `src/core/`

| File | Purpose |
|---|---|
| [Constants.h](../src/core/Constants.h) | Window size, gravity, simulation step, player/snowball tuning, scoring constants, debug colors, asset/data paths. |
| [GameApp.h](../src/core/GameApp.h) / [.cpp](../src/core/GameApp.cpp) | The 60 Hz fixed-timestep loop, state machine pointers (`current_`, `paused_`, `nextState_`), F1/H global debug toggles. Owns Window + AssetManager + InputManager + AudioManager + Session + LevelRegistry. |
| [AssetManager.h](../src/core/AssetManager.h) / [.cpp](../src/core/AssetManager.cpp) | Lazy-load registry for `sf::Texture`, `sf::Font`, `sf::SoundBuffer`, `sf::Music`. Each kept by raw pointer so address never moves. Always calls `setSmooth(false)` on textures. |
| [InputManager.h](../src/core/InputManager.h) / [.cpp](../src/core/InputManager.cpp) | Per-frame keyboard snapshot — `isHeld`, `wasJustPressed`, `wasJustReleased`. |
| [AudioManager.h](../src/core/AudioManager.h) / [.cpp](../src/core/AudioManager.cpp) | 8-voice SFX pool + streamed BGM swapper + master volume + mute. |

### `src/util/` — see §16 for full table.

### `src/entities/`

| File | Purpose |
|---|---|
| [Entity.h](../src/entities/Entity.h) / [.cpp](../src/entities/Entity.cpp) | Abstract base for every dynamic in-game object. |
| [Platform.h](../src/entities/Platform.h) / [.cpp](../src/entities/Platform.cpp) | Static AABB. Drawn as a stylized icy slab. |
| [Player.h](../src/entities/Player.h) / [.cpp](../src/entities/Player.cpp) | Composition root: InputBinding + Stats + SnowballLauncher + PowerUpController + Animator + sprite. State-driven clip selection (idle/walking/jumping/falling/throwing). |
| [InputBinding.h](../src/entities/InputBinding.h) | Per-player key binding struct + `keyboardP1()`, `keyboardP2()` factories. |
| [Stats.h](../src/entities/Stats.h) | POD: lives, score, gems, characterId, speedMul, oneHitEncase, fullScreenWrap. |
| [SnowballLauncher.h](../src/entities/SnowballLauncher.h) / [.cpp](../src/entities/SnowballLauncher.cpp) | Cooldowned snowball spawner; called by Player on Throw button press. |
| [PowerUpController.h](../src/entities/PowerUpController.h) / [.cpp](../src/entities/PowerUpController.cpp) | Per-player timed-effect ticker (speed/balloon). |
| [Animator.h](../src/entities/Animator.h) / [.cpp](../src/entities/Animator.cpp) | Flipbook helper — clip storage + frame timing + flip-via-negative-width. |

### `src/entities/snowball/`

| File | Purpose |
|---|---|
| [Snowball.h](../src/entities/snowball/Snowball.h) / [.cpp](../src/entities/snowball/Snowball.cpp) | The snowball entity. Holds `SnowballState* state_`. |
| [SnowballState.h](../src/entities/snowball/SnowballState.h) | Strategy interface. |
| [SnowballStates.h](../src/entities/snowball/SnowballStates.h) / [.cpp](../src/entities/snowball/SnowballStates.cpp) | Five concrete state classes — Flying, Encasing, EncasedResting, Rolling, BreakingFree. |

### `src/entities/enemies/`

| File | Purpose |
|---|---|
| [ColorVariant.h](../src/entities/enemies/ColorVariant.h) | Enum + per-variant stat multipliers + `variantForLevel(n)` mapper. |
| [Enemy.h](../src/entities/enemies/Enemy.h) / [.cpp](../src/entities/enemies/Enemy.cpp) | Abstract base — encase progress, sprite-sheet hooks, draw/update. |
| [GroundEnemy.h](../src/entities/enemies/GroundEnemy.h) / [.cpp](../src/entities/enemies/GroundEnemy.cpp) | Patrol-with-edge-turn intermediate. |
| [AerialEnemy.h](../src/entities/enemies/AerialEnemy.h) / [.cpp](../src/entities/enemies/AerialEnemy.cpp) | Ground+flight phase intermediate. |
| [Botom.h](../src/entities/enemies/Botom.h) / [.cpp](../src/entities/enemies/Botom.cpp) | Basic ground enemy. |
| [Iceberg.h](../src/entities/enemies/Iceberg.h) / [.cpp](../src/entities/enemies/Iceberg.cpp) | CUSTOM enemy — splits into 2 Botoms on encase. |
| [FlyingFoogaFoog.h](../src/entities/enemies/FlyingFoogaFoog.h) / [.cpp](../src/entities/enemies/FlyingFoogaFoog.cpp) | Periodic-flight enemy. |
| [Tornado.h](../src/entities/enemies/Tornado.h) / [.cpp](../src/entities/enemies/Tornado.cpp) | Variable-speed flier + knife thrower. |
| [EnemyFactory.h](../src/entities/enemies/EnemyFactory.h) / [.cpp](../src/entities/enemies/EnemyFactory.cpp) | Factory pattern — creates concrete enemies from string type names. |

### `src/entities/enemies/bosses/`

| File | Purpose |
|---|---|
| [BossPhase.h](../src/entities/enemies/bosses/BossPhase.h) | State pattern interface for boss combat phases. |
| [Boss.h](../src/entities/enemies/bosses/Boss.h) / [.cpp](../src/entities/enemies/bosses/Boss.cpp) | Abstract boss intermediate — HP, currency reward, phase pointer, defeat hook. |
| [Mogera.h](../src/entities/enemies/bosses/Mogera.h) / [.cpp](../src/entities/enemies/bosses/Mogera.cpp) | Level 5 boss + MogeraIdle/Spawn phases. |
| [MogeraChild.h](../src/entities/enemies/bosses/MogeraChild.h) / [.cpp](../src/entities/enemies/bosses/MogeraChild.cpp) | Straight-line minion spawned by Mogera. |
| [Gamakichi.h](../src/entities/enemies/bosses/Gamakichi.h) / [.cpp](../src/entities/enemies/bosses/Gamakichi.cpp) | Level 10 final boss + 3-phase artillery cycle. |

### `src/entities/projectiles/`

| File | Purpose |
|---|---|
| [Projectile.h](../src/entities/projectiles/Projectile.h) / [.cpp](../src/entities/projectiles/Projectile.cpp) | Abstract base — straight-line trajectory + screen-exit despawn. |
| [Knife.h](../src/entities/projectiles/Knife.h) / [.cpp](../src/entities/projectiles/Knife.cpp) | Tornado's projectile. |
| [Rocket.h](../src/entities/projectiles/Rocket.h) / [.cpp](../src/entities/projectiles/Rocket.cpp) | Gamakichi's projectile — explodes on platform/player contact with AoE. |

### `src/entities/pickups/`

| File | Purpose |
|---|---|
| [Pickup.h](../src/entities/pickups/Pickup.h) / [.cpp](../src/entities/pickups/Pickup.cpp) | Abstract base — gravity float, despawn timer, sprite from `Items.png`. |
| [Pickups.h](../src/entities/pickups/Pickups.h) / [.cpp](../src/entities/pickups/Pickups.cpp) | All 8 concrete pickup classes. |

### `src/levels/`

| File | Purpose |
|---|---|
| [LevelConfig.h](../src/levels/LevelConfig.h) | Parsed level POD — theme/music/gravity/boss/platforms/enemies. |
| [LevelLoader.h](../src/levels/LevelLoader.h) / [.cpp](../src/levels/LevelLoader.cpp) | Parses one `level_NN.txt`. |
| [LevelRegistry.h](../src/levels/LevelRegistry.h) / [.cpp](../src/levels/LevelRegistry.cpp) | Globs `data/levels/level_*.txt` at startup; runtime level count. |
| [World.h](../src/levels/World.h) / [.cpp](../src/levels/World.cpp) | Per-level live container — see §11. |

### `src/states/`

Every file ends in `State.h` + `State.cpp`. See §5 for the full list of 12 states.

### `src/db/` — see §12.

### `src/ui/`

| File | Purpose |
|---|---|
| [Hud.h](../src/ui/Hud.h) / [.cpp](../src/ui/Hud.cpp) | 2P-aware in-game HUD — score/lives/gems columns + boss bar. |
| [Menu.h](../src/ui/Menu.h) / [.cpp](../src/ui/Menu.cpp) | Generic vertical-list menu widget used by every menu state. |

---

## 22. Design Patterns Used

The spec required at least one. We used three, each pulling its weight:

| Pattern | Where | File |
|---|---|---|
| **Factory** | EnemyFactory decouples `LevelLoader` from concrete enemy classes. | [src/entities/enemies/EnemyFactory.cpp](../src/entities/enemies/EnemyFactory.cpp) |
| **State** | BossPhase drives Mogera (Idle↔Spawn) and Gamakichi (P1→P2→P3). | [src/entities/enemies/bosses/BossPhase.h](../src/entities/enemies/bosses/BossPhase.h) |
| **Strategy** | SnowballState — five lifecycle phases each in its own class. | [src/entities/snowball/SnowballState.h](../src/entities/snowball/SnowballState.h) |

We considered Observer / EventBus but dropped it — for a single-screen arcade game with one PlayState owning the world, direct method calls on `World` / `PlayState` are clearer than a publish-subscribe layer.

---

## 23. OOP Pillar Map

| Pillar | Implementation |
|---|---|
| **Encapsulation** | All entity state private/protected with getters/setters; e.g. [Player::stats()](../src/entities/Player.h). |
| **Inheritance** | Tornado→FlyingFoogaFoog→AerialEnemy→Enemy→Entity = depth 5; Boss subclasses similarly. |
| **Polymorphism** | Virtual `update`/`draw` on Entity; `aiUpdate` on Enemy; `flightStep` on AerialEnemy; `onSnowballHit`/`onEncased` overridden by Iceberg. |
| **Abstract classes** | `Entity`, `Enemy`, `GroundEnemy`, `AerialEnemy`, `Boss`, `Pickup`, `Projectile`, `BossPhase`, `SnowballState`, `AppState` — all pure-virtual. |
| **Composition** | `Player has-a` Stats, SnowballLauncher, PowerUpController, InputBinding, Animator, Sprite. |

---

## 24. Course Constraints

**Allowed**: `iostream`, `fstream`, `iomanip`, `sstream`, `cmath`, `cstdlib`, `ctime`, `string`, `cstring`, all SFML.

**Banned**: `vector`, `stack`, `queue`, `algorithm`, `set`, `map`, `unordered_map`, `unordered_set`, `list`, `deque`, `forward_list`, `priority_queue`, `bitset`, `tuple`, `optional`, `variant`, any STL containers/iterators/algorithms.

We use `auto` to consume `std::optional<sf::Event>` returned by `sf::WindowBase::pollEvent` so `std::optional` never appears by name in user code. SFML's internal use of these types does not violate the user-code constraint.

The `DynArray<T>` template + `OwningArray<T>` wrapper replace every needed STL container. See §16.

---

## 25. Adding a Level

1. Copy `data/levels/level_10.txt` to `data/levels/level_11.txt`.
2. Edit theme / music / boss / platforms / enemies as desired.
3. Restart the game. `LevelRegistry::scan` discovers it; the HUD shows "Level 11 / 11".
4. **No code changes, no rebuild.**

If the saved progress points to a level that no longer exists, `PlayState::onEnter` clamps it via `min(saved, registry.count())`.

---

## 26. Adding an Enemy

1. Create new files under `src/entities/enemies/` — header + cpp inheriting from `GroundEnemy` or `AerialEnemy` (or `Enemy` directly).
2. Implement `aiUpdate(float dt, World&)` for per-class behaviour.
3. Implement `sheetName()`, `idleFrameIndex()`, `walkStartIndex()`, `walkFrameCount()`, `encasedFrameIndex()` for sprite display.
4. Add a case in [EnemyFactory::create](../src/entities/enemies/EnemyFactory.cpp) recognising the new type-name string.
5. Reference the new type in any `level_NN.txt` `enemies=` block as `<typename> <variant> <x> <y>`.
6. If new sprite art ships, drop the PNG into `assets/images/`, run `tools/extract_frames.ps1`, hand-tune frame indices.
7. Build.

---

## 27. Glossary

| Term | Meaning |
|---|---|
| **Encase** | Fully covering an enemy in snow so it becomes a rollable snowball. |
| **Chain Kill** | Defeating multiple enemies with a single rolling snowball. Each chained enemy after the first adds +10 % to that enemy's score. |
| **Bonus Level** | One of two random non-boss levels per playthrough. On clear, cash-bundles fall from the top of the screen for 6 s. |
| **Star Bonus** | One random non-boss level spawns a Star pickup. Collecting it opens a 3-choice power-up overlay. |
| **Hit-box** | The invisible bounding rectangle used for collision detection. Always rectangular in this project. |
| **Color Variant** | Recolored higher-difficulty version of a base enemy used in levels 6–9. |
| **Sheet** | A single PNG containing multiple animation frames packed organically. |
| **Frame index** | Zero-based ordinal of a sprite within its sheet's `.frames` file. |
| **Clip** | A named animation in `Animator` — list of frame rects + fps + loop flag. |
| **Game Loop** | Continuous cycle of event-pump → fixed-timestep simulation → render. |

---

*End of project reference. Last updated: 2026-04-29.*
