#include "Pickups.h"

#include "../Player.h"
#include "../PowerUpController.h"
#include "../../levels/World.h"

void GemPickup::onCollect(Player& p, World&)        { p.stats().gems += 1; }
void ExtraLife::onCollect(Player& p, World&)        { p.stats().lives += 1; }
void SpeedBoost::onCollect(Player& p, World&)      { p.powerups().applySpeed(duration_); }
void SnowballPowerUp::onCollect(Player& p, World&) { p.stats().oneHitEncase   = true; }
void DistanceUp::onCollect(Player& p, World&)      { p.stats().fullScreenWrap = true; }
void BalloonMode::onCollect(Player& p, World&)     { p.powerups().applyBalloon(duration_); }
void StarBonus::onCollect(Player& p, World& world) { world.requestStarPicker(&p); }
void CashBundle::onCollect(Player& p, World&)      { p.stats().score += 1000; p.stats().gems += 10; }
