#pragma once

#include "Pickup.h"

// Concrete Pickup subclasses. Behaviour is one-line each — most just bump a
// Stats field or set a PowerUpController flag. The Items.png frame index
// each pickup uses is documented per class below.

class GemPickup : public Pickup {
public:
    explicit GemPickup(Vec2 p) : Pickup(p, 10.f) { size_ = { 18.f, 18.f }; }
    void onCollect(Player&, World&) override;
    const char* typeName() const override { return "Gem"; }
    sf::Color iconColour() const override { return sf::Color(120, 220, 255); }
    std::size_t itemFrame() const override { return 6; }
};

class ExtraLife : public Pickup {
public:
    explicit ExtraLife(Vec2 p) : Pickup(p) { size_ = { 22.f, 22.f }; }
    void onCollect(Player&, World&) override;
    const char* typeName() const override { return "ExtraLife"; }
    sf::Color iconColour() const override { return sf::Color(255, 100, 100); }
    std::size_t itemFrame() const override { return 8; }
};

class SpeedBoost : public Pickup {
public:
    explicit SpeedBoost(Vec2 p, float duration = 15.f) : Pickup(p), duration_(duration) { size_ = { 22.f, 22.f }; }
    void onCollect(Player&, World&) override;
    const char* typeName() const override { return "SpeedBoost"; }
    sf::Color iconColour() const override { return sf::Color(180, 255, 120); }
    std::size_t itemFrame() const override { return 4; }
private:
    float duration_;
};

class SnowballPowerUp : public Pickup {
public:
    explicit SnowballPowerUp(Vec2 p) : Pickup(p) { size_ = { 22.f, 22.f }; }
    void onCollect(Player&, World&) override;
    const char* typeName() const override { return "SnowballPower"; }
    sf::Color iconColour() const override { return sf::Color(220, 220, 255); }
    std::size_t itemFrame() const override { return 1; }
};

class DistanceUp : public Pickup {
public:
    explicit DistanceUp(Vec2 p) : Pickup(p) { size_ = { 22.f, 22.f }; }
    void onCollect(Player&, World&) override;
    const char* typeName() const override { return "DistanceUp"; }
    sf::Color iconColour() const override { return sf::Color(255, 220, 120); }
    std::size_t itemFrame() const override { return 5; }
};

class BalloonMode : public Pickup {
public:
    explicit BalloonMode(Vec2 p, float duration = 10.f) : Pickup(p), duration_(duration) { size_ = { 22.f, 22.f }; }
    void onCollect(Player&, World&) override;
    const char* typeName() const override { return "BalloonMode"; }
    sf::Color iconColour() const override { return sf::Color(255, 180, 255); }
    std::size_t itemFrame() const override { return 11; }
private:
    float duration_;
};

class StarBonus : public Pickup {
public:
    explicit StarBonus(Vec2 p) : Pickup(p, 100.f) { applyGravity_ = false; size_ = { 22.f, 22.f }; }
    void onCollect(Player&, World&) override;
    const char* typeName() const override { return "Star"; }
    sf::Color iconColour() const override { return sf::Color(255, 240, 80); }
    std::size_t itemFrame() const override { return 14; }
};

class CashBundle : public Pickup {
public:
    explicit CashBundle(Vec2 p) : Pickup(p, 6.f) { size_ = { 22.f, 22.f }; }
    void onCollect(Player&, World&) override;
    const char* typeName() const override { return "Cash"; }
    sf::Color iconColour() const override { return sf::Color(120, 220, 120); }
    std::size_t itemFrame() const override { return 0; }
};
