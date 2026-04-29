#pragma once

#include <cstdlib>

// Thin wrapper around cstdlib rand/srand. Course constraints disallow <random>
// (the better PRNG headers), so we make do with rand() and document the
// limitation. Quality is fine for game randomness — drop chances, AI choices,
// procedural placement.
class Rng {
public:
    static void seed(unsigned int s) { std::srand(s); }

    // Inclusive range. lo must be <= hi.
    static int intRange(int lo, int hi) {
        if (hi <= lo) return lo;
        return lo + std::rand() % (hi - lo + 1);
    }

    // Uniform float in [lo, hi).
    static float floatRange(float lo, float hi) {
        float t = static_cast<float>(std::rand()) / static_cast<float>(RAND_MAX);
        return lo + t * (hi - lo);
    }

    // Returns true with probability percent/100.
    static bool chancePercent(int percent) {
        if (percent <= 0) return false;
        if (percent >= 100) return true;
        return intRange(1, 100) <= percent;
    }

    // Pick a random element from a fixed C array.
    template <typename T>
    static const T& choice(const T* arr, std::size_t n) {
        return arr[intRange(0, static_cast<int>(n) - 1)];
    }
};
