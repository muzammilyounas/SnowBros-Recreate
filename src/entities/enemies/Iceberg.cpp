#include "Iceberg.h"

#include "Botom.h"
#include "../../levels/World.h"

Iceberg::Iceberg(ColorVariant variant)
    : GroundEnemy(variant, /*hitsToEncase=*/1, /*baseSpeed=*/0.f) {
    size_ = { 36.f, 36.f };
    setPointRange(150, 600);
    vel_.x = 0.f;
}

void Iceberg::aiUpdate(float dt, World& world) {
    applyGravity(dt);
    world.moveAndCollide(*this, dt);
    vel_.x = 0.f;
}

void Iceberg::onEncased(World& world) {
    auto* a = new Botom(variant_);
    a->setPosition({ pos_.x - 8.f, pos_.y });
    a->setVelocity({ -120.f, -180.f });
    auto* b = new Botom(variant_);
    b->setPosition({ pos_.x + 8.f, pos_.y });
    b->setVelocity({  120.f, -180.f });
    world.spawnEnemy(a);
    world.spawnEnemy(b);
    alive_ = false;     // Iceberg itself is gone
}
