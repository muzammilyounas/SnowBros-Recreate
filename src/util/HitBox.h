#pragma once

#include "Vec2.h"

// Axis-aligned bounding box used for every collision check in the game.
// Position is the top-left corner. Width and height are non-negative.
struct HitBox {
    float x = 0.f, y = 0.f, w = 0.f, h = 0.f;

    HitBox() = default;
    HitBox(float x_, float y_, float w_, float h_) : x(x_), y(y_), w(w_), h(h_) {}
    HitBox(Vec2 topLeft, Vec2 size) : x(topLeft.x), y(topLeft.y), w(size.x), h(size.y) {}

    float right()  const { return x + w; }
    float bottom() const { return y + h; }
    Vec2  centre() const { return { x + w * 0.5f, y + h * 0.5f }; }

    // Strict overlap test (touching edges do not count as colliding).
    bool intersects(const HitBox& o) const {
        return x < o.right()  && right()  > o.x
            && y < o.bottom() && bottom() > o.y;
    }

    bool contains(Vec2 p) const {
        return p.x >= x && p.x <= right() && p.y >= y && p.y <= bottom();
    }
};
