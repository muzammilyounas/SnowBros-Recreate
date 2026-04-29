# Snow Bros — CS1004 OOP Project (Spring 2026)

A from-scratch 10-level replica of Toaplan's *Snow Bros* (1990), implemented in
C++17 with SFML 3 under the **CS1004 Object-Oriented Programming** course's
hard library constraints.

## Build (Windows / MSYS2 UCRT64 — recommended)

```powershell
# from PowerShell, in the project root
.\build.ps1
.\SnowBros.exe
```

The build script invokes the MSYS2 UCRT64 `g++` directly (no `make` or `cmake`
required) and links against SFML 3.0 from the same toolchain.

### Prerequisites

```bash
pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-sfml
```

### Alternate build paths

- **CMake**: `cmake -B build && cmake --build build`
- **make**: `make`
- **bash**: `bash build.sh`   *(disabled in the agent's sandbox; works on a normal MSYS2 shell)*

## Controls

| Action            | Player 1            | Player 2            |
|-------------------|---------------------|---------------------|
| Move Left         | A or Left Arrow     | Numpad 4            |
| Move Right        | D or Right Arrow    | Numpad 6            |
| Jump              | W or Up Arrow       | Numpad 8            |
| Throw Snowball    | Space               | Numpad 0            |
| Pause             | Esc or P            | Esc or P            |
| Toggle Hitboxes   | H                   | H                   |
| Toggle Full Debug | F1                  | F1                  |

## First-time use

1. Run the game; the main menu appears.
2. Choose `Login / Register`. **Tab** between Username / Password / (Email);
   **Shift+Tab** toggles between Login and Register modes; **Enter** submits.
3. Pick a character. **Up/Down** to move row, **Left/Right** to change value,
   **Enter** to start.
4. Play! Walk into any encased enemy to roll it; chain it into others for
   bonus points.

## Compliance with course constraints

Allowed headers used: `<iostream>`, `<fstream>`, `<iomanip>`, `<sstream>`,
`<cmath>`, `<cstdlib>`, `<ctime>`, `<string>`, `<cstring>`, all SFML.

Banned containers (`vector`, `map`, `list`, `stack`, `queue`, `algorithm`,
`tuple`, `optional`, `variant`, etc.) are NOT used as data structures in
gameplay code. The `std::optional<sf::Event>` type returned by SFML 3's
`pollEvent` is consumed via `auto`, so it never appears in user code.

The `std::vector` replacement is `DynArray<T>` in
[src/util/DynArray.h](src/util/DynArray.h) — a templated rule-of-five
container with `push`, `swapRemove` (O(1) for unordered owning lists like
enemies/projectiles), and `shiftRemove` (O(n) for ordered lists like the
leaderboard).

## OOP pillars

| Pillar           | Implementation                                                                      |
|------------------|-------------------------------------------------------------------------------------|
| **Encapsulation**| All entity state private/protected with getters; e.g. [Player::stats()](src/entities/Player.h) |
| **Inheritance**  | `Tornado → FlyingFoogaFoog → AerialEnemy → Enemy → Entity` (depth 5)                |
|                  | `Botom → GroundEnemy → Enemy → Entity` (depth 4)                                    |
|                  | `Mogera, Gamakichi → Boss → Enemy → Entity` (depth 4)                              |
| **Polymorphism** | Virtual `update`/`draw` on `Entity`; `aiUpdate` on `Enemy`; `flightStep` on `AerialEnemy`; `onSnowballHit`/`onEncased` overridden by `Iceberg`. |
| **Abstract classes** | `Entity`, `Enemy`, `GroundEnemy`, `AerialEnemy`, `Boss`, `Pickup`, `Projectile`, `BossPhase`, `SnowballState`, `AppState` |
| **Composition**  | `Player` *has-a* `Stats`, `SnowballLauncher`, `PowerUpController`, `InputBinding`, `Animator` |

## Design patterns

| Pattern      | Where                                                                              |
|--------------|------------------------------------------------------------------------------------|
| **Factory**  | [EnemyFactory::create](src/entities/enemies/EnemyFactory.cpp) decouples LevelLoader from concrete enemy classes. |
| **State**    | [BossPhase](src/entities/enemies/bosses/BossPhase.h) drives Mogera's Idle/Spawn cycle and Gamakichi's three combat phases. |
| **Strategy** | [SnowballState](src/entities/snowball/SnowballState.h) — Flying / Encasing / EncasedResting / Rolling / BreakingFree. |

## Data-driven scalability

The level count is **never hardcoded**. `LevelRegistry::scan` globs
`data/levels/level_*.txt` at startup, sorts lexicographically, and exposes a
runtime `count()`. Adding levels 11-20 is a matter of dropping more
`level_NN.txt` files in `data/levels/` — no engine changes required.

Each level file is plain text with a `key=value` header followed by
`platforms=N` and `enemies=M` lists. See [data/levels/level_03.txt](data/levels/level_03.txt)
for a typical example.

## File-based persistence

| File                                     | Records                                                                       |
|------------------------------------------|-------------------------------------------------------------------------------|
| `data/users.txt`                         | `user_id\|username\|password_hash\|salt\|email\|created_at`                   |
| `data/progress.txt`                      | `user_id\|current_level\|lives_remaining\|gem_count\|high_score\|last_updated`|
| `data/leaderboard.txt`                   | `entry_id\|user_id\|username\|score\|level_reached\|recorded_at`              |

Passwords are hashed with `FNV-1a + per-user 16-byte salt + 10 000 rounds`
([src/util/Hash.cpp](src/util/Hash.cpp)). This is **demo-grade** for an
academic exercise; production systems must use bcrypt or argon2.

## Hit-box debug overlay

- **H** — toggle bare AABB outlines (green=Player, red=Enemy, yellow=Projectile, blue=Platform, magenta=Pickup).
- **F1** — toggle the full debug overlay (hitboxes + per-entity counters in the HUD).

Both toggles work without restarting the game.

## Asset attribution

Sprite assets in `assets/images/` are credited to **playgames189** as marked
inside the embedded credit panel in `Botom_Pink.png`. Background music
streams (`*.ogg`) are placeholders; replace with your own assets if desired.

The fonts in `assets/fonts/` (`game.ttf`, `arial.ttf`) are Microsoft system
fonts copied at build time from `C:\Windows\Fonts\`.

## Project layout

```
src/
├── core/        GameApp, AssetManager, InputManager, AudioManager, Constants
├── util/        DynArray<T>, OwningArray<T>, Rng, StringHelp, FileIO, Hash, HitBox, Vec2
├── entities/
│   ├── snowball/      Snowball + 5 SnowballStates (Strategy)
│   ├── enemies/       Enemy, GroundEnemy, AerialEnemy, Botom, FFF, Tornado, Iceberg, EnemyFactory
│   │   └── bosses/    Boss, BossPhase, Mogera, Gamakichi, MogeraChild
│   ├── projectiles/   Projectile, Knife, Rocket
│   ├── pickups/       Pickup + 8 concretes (gems, lives, power-ups, star, cash)
│   ├── Player, Platform, Animator, SnowballLauncher, PowerUpController, Stats, InputBinding
├── levels/      LevelConfig, LevelLoader, LevelRegistry, World
├── states/      AppState, MenuState, LoginState, CharSelectState, PlayState, PauseState,
│                 ShopState, SettingsState, StarPickerState, LevelCompleteState,
│                 GameOverState, LeaderboardState
├── db/          UserDb, ProgressDb, LeaderboardDb, Session, UserRecord
└── ui/          Hud, Menu

data/
├── levels/      level_01.txt … level_10.txt
└── (users / progress / leaderboard auto-created on first save)

assets/
├── images/      sprite sheets (playgames189)
├── fonts/       ttf
└── sounds/      ogg
```

## Scoring and rewards

| Source                  | Score              | Currency |
|-------------------------|--------------------|----------|
| Botom kill              | 100–500 random     | —        |
| FlyingFoogaFoog kill    | 200–800 random     | —        |
| Tornado kill            | 300–1200 random    | —        |
| Mogera defeat           | +5000              | +200 gems each surviving player |
| Gamakichi defeat        | +10000             | +500 gems each surviving player |
| Chain kill bonus        | +10% per chained enemy after the first |
| Bonus level cash bundle | +1000 / +10 gems each |   |

Two non-boss levels (chosen randomly at the start of each playthrough) are
designated **bonus levels**: clearing all enemies triggers a 6-second cash
rain. One non-boss level spawns the **Star** pickup which opens a 3-choice
power-up picker overlay.

## Known limitations

- SFX (snowball throw, hit, etc.) are not yet wired; only background music plays.
- Sprite animations from the provided sheets are not yet driven from frame
  rectangles — the code uses coloured rectangles as placeholders. The
  `Animator` class (src/entities/Animator.h) is in place to enable this
  later.
- The custom `Iceberg` enemy spawns two Botoms on encase (creativity bonus).
