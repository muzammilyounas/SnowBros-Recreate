#pragma once

#include <SFML/Graphics/Sprite.hpp>
#include <string>
#include "../util/DynArray.h"

// Animator drives a flip-book of texture rectangles over a single sf::Sprite.
// Each clip has its own fps and looping flag; clips are added by name and
// activated by play(name).
class Animator {
public:
    struct Clip {
        std::string name;
        DynArray<sf::IntRect> frames;
        float fps;
        bool  looping;
    };

    void addClip(const std::string& name, const DynArray<sf::IntRect>& frames,
                 float fps, bool looping);
    void play(const std::string& name);    // no-op if already playing the named clip
    void update(float dt);
    void apply(sf::Sprite& sprite, bool flipHorizontal) const;

    const std::string& current() const { return currentName_; }
    bool finished() const { return finished_; }

private:
    DynArray<Clip> clips_;
    std::string    currentName_;
    int            currentClip_ = -1;
    int            frameIndex_  = 0;
    float          accum_       = 0.f;
    bool           finished_    = false;
};
