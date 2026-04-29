#pragma once

class Player;

// PowerUpController — tracks per-player timed power-ups. SpeedBoost and
// BalloonMode tick down each frame; the level-end ones (SnowballPowerUp,
// DistanceUp) are flags on Stats and not handled here.
class PowerUpController {
public:
    void tick(float dt, Player& owner);
    void applySpeed  (float duration);
    void applyBalloon(float duration);

    bool  isBalloonActive() const { return balloon_ > 0.f; }
    float balloonRemaining() const { return balloon_; }
    float speedRemaining()   const { return speed_; }

private:
    float speed_   = 0.f;
    float balloon_ = 0.f;
};
