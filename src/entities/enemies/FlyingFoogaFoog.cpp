#include "FlyingFoogaFoog.h"

FlyingFoogaFoog::FlyingFoogaFoog(ColorVariant variant)
    : AerialEnemy(variant, /*hitsToEncase=*/2, /*groundSpeed=*/100.f,
                  /*flightDuration=*/3.5f, /*groundDuration=*/4.f) {
    size_ = { 32.f, 32.f };
    setPointRange(200, 800);
    flightSpeed_ = 160.f;
}

const char* FlyingFoogaFoog::sheetName() const {
    switch (variant_) {
        case ColorVariant::Red:    return "FlyingFoogaFoog_Red.png";
        case ColorVariant::Green:  return "FlyingFoogaFoog_Orange.png";
        case ColorVariant::Blue:   return "FlyingFoogaFoog_Blue.png";
        case ColorVariant::Purple: return "FlyingFoogaFoog_Blue.png";
    }
    return "FlyingFoogaFoog_Red.png";
}
