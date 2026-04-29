#include "Animator.h"

void Animator::addClip(const std::string& name, const DynArray<sf::IntRect>& frames,
                       float fps, bool looping) {
    Clip c;
    c.name = name;
    c.frames = frames;
    c.fps = fps;
    c.looping = looping;
    clips_.push(std::move(c));
}

void Animator::play(const std::string& name) {
    if (currentName_ == name) return;
    for (std::size_t i = 0; i < clips_.size(); ++i) {
        if (clips_[i].name == name) {
            currentName_ = name;
            currentClip_ = static_cast<int>(i);
            frameIndex_  = 0;
            accum_       = 0.f;
            finished_    = false;
            return;
        }
    }
}

void Animator::update(float dt) {
    if (currentClip_ < 0) return;
    Clip& c = clips_[static_cast<std::size_t>(currentClip_)];
    if (c.frames.size() <= 1) return;
    accum_ += dt;
    float frameDur = (c.fps > 0.f) ? (1.f / c.fps) : 1.f;
    while (accum_ >= frameDur) {
        accum_ -= frameDur;
        ++frameIndex_;
        if (frameIndex_ >= static_cast<int>(c.frames.size())) {
            if (c.looping) frameIndex_ = 0;
            else { frameIndex_ = static_cast<int>(c.frames.size()) - 1; finished_ = true; break; }
        }
    }
}

void Animator::apply(sf::Sprite& sprite, bool flipHorizontal) const {
    if (currentClip_ < 0) return;
    const Clip& c = clips_[static_cast<std::size_t>(currentClip_)];
    if (c.frames.empty()) return;
    sf::IntRect r = c.frames[static_cast<std::size_t>(frameIndex_)];
    if (flipHorizontal) {
        r.position.x  += r.size.x;
        r.size.x      = -r.size.x;
    }
    sprite.setTextureRect(r);
}
