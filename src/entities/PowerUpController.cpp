#include "PowerUpController.h"

#include "Player.h"

void PowerUpController::tick(float dt, Player& owner) {
    if (speed_ > 0.f) {
        speed_ -= dt;
        owner.stats().speedMul = 1.5f;
        if (speed_ <= 0.f) { speed_ = 0.f; owner.stats().speedMul = 1.f; }
    } else {
        owner.stats().speedMul = 1.f;
    }

    if (balloon_ > 0.f) {
        balloon_ -= dt;
        if (balloon_ < 0.f) balloon_ = 0.f;
    }
}

void PowerUpController::applySpeed(float duration) {
    if (duration > speed_) speed_ = duration;
}

void PowerUpController::applyBalloon(float duration) {
    if (duration > balloon_) balloon_ = duration;
}
