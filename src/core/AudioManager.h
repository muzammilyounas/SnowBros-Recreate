#pragma once

#include <SFML/Audio/Sound.hpp>
#include <string>
#include "../util/DynArray.h"

class AssetManager;

// AudioManager fronts the AssetManager for playback. Short SFX get a small
// pool of sf::Sound voices that are cycled round-robin; long-form .ogg
// background music is streamed via sf::Music. Volume is controlled by a
// single master percentage, applied uniformly to both pools.
class AudioManager {
public:
    explicit AudioManager(AssetManager& assets);

    // Trigger a one-shot SFX. If all voices are busy the oldest is overridden.
    void playSfx(const std::string& soundName);

    // Replace the currently playing background music. If `name` matches the
    // currently playing track this is a no-op so re-entries do not restart.
    void playMusic(const std::string& name, bool looping = true);
    void stopMusic();

    void  setMasterVolume(float percent);  // 0..100
    float masterVolume() const { return masterPercent_; }

    void setMuted(bool m);
    bool isMuted() const { return muted_; }

private:
    static constexpr std::size_t SFX_VOICES = 8;

    AssetManager& assets_;
    DynArray<sf::Sound*> voices_;          // size == SFX_VOICES once initialised
    std::size_t          nextVoice_ = 0;

    std::string currentMusic_;
    float       masterPercent_ = 80.f;
    bool        muted_ = false;

    float effectiveVolume() const { return muted_ ? 0.f : masterPercent_; }
};
