# Snow Bros — Design Decisions (CS1004 OOP)

Companion to the source code. Captures the *why* behind the structure for the
written report.

## 1. The no-STL-containers constraint shapes everything

The course bans `vector`, `map`, `list`, `stack`, `algorithm`, `tuple`,
`optional`, `variant`, etc. We hand-rolled a single primary container,
`DynArray<T>` ([src/util/DynArray.h](../src/util/DynArray.h)), used wherever
runtime-sized storage is needed (enemies, projectiles, pickups, leaderboard,
level paths, save records). It demonstrates:

- Template parametrisation
- Rule-of-five (deep copy, copy-and-swap assignment, move ctor / move
  assignment, RAII destructor)
- Doubling growth policy
- Two erase variants — `swapRemove` (O(1), unordered owning lists) and
  `shiftRemove` (O(n), order-preserving).

`OwningArray<T>` wraps `DynArray<T*>` and additionally `delete`s every
element on `clear()` / destruction. Without it, leaks of polymorphic Entity
pointers are nearly invisible.

For known-cap structures we use plain `T arr[N]` — the InputManager's two
parallel `bool[KeyCount]` arrays, the StarPicker's three-option array, the
audio voice pool. This is a deliberate signal that we know when *not* to
reach for the heap container.

## 2. Inheritance hierarchy is honest, not literal

The spec says "Tornado extends FlyingFoogaFoog extends Botom." Taken
literally that's a Liskov violation — a Tornado is-a Botom does not hold.
We split the chain into honest abstract intermediates:

```
Enemy → GroundEnemy → Botom, Iceberg, MogeraChild
Enemy → AerialEnemy → FlyingFoogaFoog → Tornado
Enemy → Boss → Mogera, Gamakichi
```

This still satisfies the *minimum-depth-3* requirement on every branch and
keeps `is-a` defensible. The trade-off (departing from the literal spec
chain) is documented inline.

## 3. Three design patterns, each pulling its weight

We deliberately avoided "pattern collecting." The three present each solve a
real problem:

- **Factory** — `EnemyFactory::create(type, variant, pos)` is the *only*
  place in the codebase that knows concrete enemy types. `LevelLoader`
  parses a string from the level file and calls the factory. Adding a new
  enemy type is a one-line factory edit.

- **State** — Bosses cycle attack phases. `Mogera` alternates Idle ⇄ Spawn;
  `Gamakichi` progresses P1 → P2 → P3 on HP thresholds. Each phase is a
  separate class implementing `BossPhase::update`. Without this pattern,
  the boss class would balloon into a giant if-else over an enum.

- **Strategy** — `Snowball` is a state machine where each state has its own
  update logic (Flying screen-wraps, Encasing increments a timer, Rolling
  applies physics + collision-with-enemies). Implementing this with an
  enum + switch would couple all 5 states' code into one function. The
  Strategy implementation lets each state live in its own ~30-line class
  in `SnowballStates.cpp`.

We considered a fourth pattern (Observer / EventBus) but dropped it after
review — for a single-screen arcade game, direct method calls on
`World` / `PlayState` are clearer than a publish-subscribe layer with one
publisher type and three subscribers.

## 4. Composition over inheritance for `Player`

`Player` does NOT inherit `SnowballLauncher` or `PowerUpController`. It
*has* them as members:

```
class Player : public Entity {
    InputBinding      binding_;
    Stats             stats_;
    SnowballLauncher  launcher_;
    PowerUpController powerups_;
    ...
};
```

This is the textbook "composition over inheritance" example, and the spec
explicitly mentions `Player has SnowballLauncher`.

## 5. Data-driven levels

Levels live in `data/levels/level_NN.txt` as plain key-value text plus enemy
spawn lists. `LevelRegistry::scan` globs the directory at startup; the count
of levels is whatever's on disk. No `MAX_LEVELS` constant exists in code.

Adding levels 11–20 is a copy-and-edit operation. The progress save
(`data/progress.txt`) is clamped on load so a stale save pointing to a
removed level degrades gracefully.

## 6. Multiplayer engineered from day one

`Player` takes an `InputBinding` struct at construction; it never reads
`sf::Keyboard::isKeyPressed` directly. `World` holds an `OwningArray<Player>`
sized 1 or 2 depending on character-select. The HUD reads the array size and
draws either one or two stat columns. This is much cheaper to engineer
upfront than to retrofit later.

## 7. Persistence: text, not binary

`data/users.txt`, `data/progress.txt`, `data/leaderboard.txt` are pipe-
delimited text. A grader can `cat` them mid-demo to prove the data is real.
We rewrite each file in full on every save (small N, simpler than
update-vs-append).

Passwords are hashed with FNV-1a + 16-byte salt + 10000 rounds. We
explicitly comment that this is academic-grade only and production must use
bcrypt/argon2.

## 8. Fixed-timestep simulation

`GameApp::run` uses a fixed-step accumulator (60 Hz simulation, render free
to run faster) so collision detection is frame-rate-independent. Without
this pattern, lag spikes during the demo would cause the snowball to skip
through enemies or platforms.

## 9. SFML 3 vs 2.6

We targeted **SFML 3.0** because that's what the dev environment had
installed via MSYS2. The relevant API differences from 2.6:

- `sf::Event` is now a variant; we use `event.is<T>()` and `event.getIf<T>()`.
- `pollEvent` returns `std::optional<sf::Event>` — consumed via `auto`, so
  `std::optional` never appears in user code by name.
- `sf::Keyboard::Key` is a scoped enum (`sf::Keyboard::Key::A`).
- Some load-from-file APIs renamed (`sf::Font::openFromFile`).
- `sf::Sprite` requires a texture at construction (no default ctor) — we
  store sprites as heap pointers and lazy-init on the first `update()`.

The course's "all SFML libraries allowed" clause covers this without issue.

## 10. Sprite-sheet wiring via auto-extraction

The provided assets are organically packed sheets (16 PNGs, 10–60 frames
each, no uniform grid). Hand-coding ~150 frame rectangles by eye would have
been a 4-hour error-prone exercise; instead we wrote a 200-line PowerShell
extractor ([tools/extract_frames.ps1](../tools/extract_frames.ps1)) that:

1. Locks each PNG via `System.Drawing.Bitmap`, snapshots the alpha channel.
2. Scans rows top→bottom marking each as "filled" if any pixel has alpha
   > 16; runs of filled rows separated by ≥ 3 transparent rows form
   horizontal **bands**.
3. Within each band, scans columns left→right with the same gap-tolerance
   to find the bbox of each individual frame.
4. Tightens the y-range per column-band to actual non-empty rows (so two
   frames stacked vertically within one band still get separated).
5. Filters small dust (< 16 px) and ultra-flat label rectangles (aspect
   ratio > 4.5 with height < 30 — kills the "playgames189" credit panels).
6. Writes one `data/sprites/<name>.frames` file per sheet (`x y w h` per
   line) plus a `<name>.boxed.png` debug visualization with red rectangles
   and frame indices burnt onto the sheet.

The extractor handled 14 of 15 sheets cleanly. **Mogera.png** failed —
the three idle boss bodies touch each other with no transparent gaps, so
the entire top section merged into one giant bbox. We kept the auto-output
for the working sheets and hand-coded the 18 frame rectangles for Mogera
([data/sprites/Mogera.frames](../data/sprites/Mogera.frames)). This hybrid
approach was the right trade-off — the alternative was either a more
complex flood-fill segmenter (overkill) or an entire week of hand-coding.

At runtime, [SpriteSheet](../src/util/SpriteSheet.h) loads every `.frames`
file from `data/sprites/` and exposes
`frame(sheetName, index) → sf::IntRect`. Each `Enemy` subclass declares a
virtual `sheetName()` plus four index hooks (`idleFrameIndex()`,
`walkStartIndex()`, `walkFrameCount()`, `encasedFrameIndex()`) — the base
class handles all the `Animator` setup and `sf::Sprite` rendering.

Color variants map to physical sheets: `Botom Red→Botom_Pink`,
`Green→Botom_Orange`, `Blue/Purple→Botom_Blue`. Same shape for FFF and
Tornado. This is documented in
[docs/PROJECT_REFERENCE.md §14](PROJECT_REFERENCE.md).

## 11. Composition extends to sprite ownership

`Player` and `Enemy` each carry a `mutable sf::Sprite* sprite_` and an
`Animator animator_` member. `mutable` because `Player::draw` is `const`
but needs to call `setTextureRect`/`setPosition`/`setScale` on the sprite.
Lazy-init via `world.app().assets().getTexture(...)` deferred to first
update so the asset chain is owned by `GameApp::AssetManager` (single
texture instance shared across all entities of a class). Heap allocation
+ explicit `delete` in destructor so we keep the no-`<memory>` line.
