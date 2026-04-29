#pragma once

// Enemy color variants drive difficulty scaling for levels 6-9. Red is the
// baseline; each step up multiplies speed and adds extra hits to encase.
enum class ColorVariant {
    Red,
    Green,
    Blue,
    Purple
};

struct VariantStats {
    float speedMul;
    int   extraEncaseHits;
    float projectileSpeedMul;
};

inline VariantStats variantStats(ColorVariant v) {
    switch (v) {
        case ColorVariant::Red:    return { 1.00f, 0, 1.00f };
        case ColorVariant::Green:  return { 1.25f, 1, 1.20f };
        case ColorVariant::Blue:   return { 1.50f, 2, 1.30f };
        case ColorVariant::Purple: return { 1.75f, 3, 1.50f };
    }
    return { 1.f, 0, 1.f };
}

inline ColorVariant variantForLevel(int levelNumber) {
    if (levelNumber <= 5)      return ColorVariant::Red;
    else if (levelNumber <= 7) return ColorVariant::Green;
    else if (levelNumber <= 8) return ColorVariant::Blue;
    else                       return ColorVariant::Purple;
}
