#pragma once

class Snowball;
class World;

// Strategy interface for snowball lifecycle states.
class SnowballState {
public:
    virtual ~SnowballState() = default;
    virtual void onEnter(Snowball&)                             {}
    virtual void update(Snowball&, float dt, World& world) = 0;
    virtual const char* name() const                       = 0;
};
