#pragma once

// Global tunables. Centralised so balance can be tweaked in one place.
namespace constants {

// Window / world dimensions.
constexpr unsigned WINDOW_W = 800;
constexpr unsigned WINDOW_H = 600;
constexpr float    PLAY_W   = 800.0f;
constexpr float    PLAY_H   = 540.0f;   // remaining 60px reserved for HUD

// Fixed-timestep simulation rate. Frame rendering can run faster; physics steps
// are decoupled so collision detection is frame-rate-independent.
constexpr double SIM_STEP    = 1.0 / 60.0;       // 60 Hz simulation
constexpr double MAX_FRAME   = 0.25;             // anti spiral-of-death clamp
constexpr unsigned RENDER_FPS_CAP = 60;

// Physics.
constexpr float GRAVITY        = 1500.0f;        // px/s^2
constexpr float TERMINAL_VEL_Y = 1200.0f;
constexpr float JUMP_VEL       = -650.0f;        // negative = up

// Player tuning.
constexpr float PLAYER_SPEED       = 220.0f;
constexpr float PLAYER_SPEED_BOOST = 1.5f;
constexpr float PLAYER_W           = 32.0f;
constexpr float PLAYER_H           = 40.0f;

// Snowball tuning.
constexpr float SNOWBALL_SPEED     = 600.0f;
constexpr float SNOWBALL_RANGE_DEFAULT = 280.0f; // pixels of travel before dying
constexpr float SNOWBALL_THROW_COOLDOWN = 0.30f; // seconds between throws
constexpr float SNOWBALL_ENCASE_TIME = 0.5f;     // seconds to fully encase
constexpr float SNOWBALL_BREAK_FREE_DELAY = 3.0f;// seconds before encased shakes free
constexpr float SNOWBALL_ROLL_SPEED = 480.0f;    // initial roll velocity
constexpr float SNOWBALL_ROLL_DECEL = 60.0f;     // friction when rolling on ground
constexpr float SNOWBALL_W = 28.0f;
constexpr float SNOWBALL_H = 28.0f;

// Lives / scoring.
constexpr int   STARTING_LIVES = 2;
constexpr int   GEM_DROP_PCT   = 30;             // chain-kill drop chance
constexpr int   POWERUP_DROP_PCT = 10;
constexpr int   LIFE_DROP_PCT  = 2;
constexpr int   CHAIN_BONUS_PCT = 10;            // +10% per chained enemy

// Boss currency rewards.
constexpr int MOGERA_GEM_REWARD     = 200;
constexpr int GAMAKICHI_GEM_REWARD  = 500;
constexpr int MOGERA_SCORE_REWARD   = 5000;
constexpr int GAMAKICHI_SCORE_REWARD = 10000;

// Hit-box debug colours (RGB packed).
constexpr unsigned DEBUG_COLOR_PLAYER     = 0x00FF00FF;
constexpr unsigned DEBUG_COLOR_ENEMY      = 0xFF0000FF;
constexpr unsigned DEBUG_COLOR_PROJECTILE = 0xFFFF00FF;
constexpr unsigned DEBUG_COLOR_PLATFORM   = 0x0080FFFF;
constexpr unsigned DEBUG_COLOR_PICKUP     = 0xFF00FFFF;

// Asset directory (resolved relative to the executable at runtime).
constexpr const char* ASSET_DIR = "assets";
constexpr const char* DATA_DIR  = "data";
constexpr const char* LEVELS_DIR = "data/levels";

} // namespace constants
