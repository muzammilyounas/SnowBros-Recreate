#pragma once

#include "SnowballState.h"

class FlyingState : public SnowballState {
public:
    void onEnter(Snowball&) override;
    void update(Snowball& sb, float dt, World& world) override;
    const char* name() const override { return "Flying"; }
private:
    float traveled_ = 0.f;
};

class EncasingState : public SnowballState {
public:
    void onEnter(Snowball&) override;
    void update(Snowball& sb, float dt, World& world) override;
    const char* name() const override { return "Encasing"; }
private:
    float timer_ = 0.f;
};

class EncasedRestingState : public SnowballState {
public:
    void onEnter(Snowball&) override;
    void update(Snowball& sb, float dt, World& world) override;
    const char* name() const override { return "EncasedResting"; }
private:
    float freeTimer_ = 0.f;
};

class RollingState : public SnowballState {
public:
    void onEnter(Snowball&) override;
    void update(Snowball& sb, float dt, World& world) override;
    const char* name() const override { return "Rolling"; }
};

class BreakingFreeState : public SnowballState {
public:
    void onEnter(Snowball&) override;
    void update(Snowball& sb, float dt, World& world) override;
    const char* name() const override { return "BreakingFree"; }
};
