#pragma once

#include <SFML/Graphics/Rect.hpp>
#include <string>
#include "DynArray.h"

// SpriteSheet — runtime registry of frame rectangles per sheet name.
// Loads `data/sprites/<name>.frames` files at startup; each line is
// "x y w h" and represents one frame's rectangle within the matching
// PNG (assets/images/<name>.png).
//
// Singleton accessor used by Player / Enemy / Pickup at construction:
//     auto& s = SpriteSheet::instance();
//     sf::IntRect r = s.frame("Botom_Pink.png", 1);
class SpriteSheet {
public:
    static SpriteSheet& instance();

    // Load every *.frames file under the given directory.
    void loadAll(const std::string& dir);

    // Returns true if the named sheet has at least `n+1` frames.
    bool hasFrame(const std::string& sheetPng, std::size_t index) const;

    // Returns the IntRect for sheet+index, or a {0,0,0,0} rect if unknown.
    sf::IntRect frame(const std::string& sheetPng, std::size_t index) const;

    std::size_t frameCount(const std::string& sheetPng) const;

private:
    struct Sheet {
        std::string             name;     // e.g. "Botom_Pink.png"
        DynArray<sf::IntRect>   frames;
    };

    const Sheet* findSheet(const std::string& sheetPng) const;
    DynArray<Sheet> sheets_;
};
