#include "Botom.h"

Botom::Botom(ColorVariant variant)
    : GroundEnemy(variant, /*hitsToEncase=*/2, /*baseSpeed=*/80.f) {
    size_ = { 32.f, 32.f };
    setPointRange(100, 500);
}

const char* Botom::sheetName() const {
    switch (variant_) {
        case ColorVariant::Red:    return "Botom_Pink.png";
        case ColorVariant::Green:  return "Botom_Orange.png";
        case ColorVariant::Blue:   return "Botom_Blue.png";
        case ColorVariant::Purple: return "Botom_Blue.png";
    }
    return "Botom_Pink.png";
}
