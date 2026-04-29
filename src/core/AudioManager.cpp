#include "AudioManager.h"

#include "AssetManager.h"

AudioManager::AudioManager(AssetManager& assets) : assets_(assets) {
    // Pre-create the SFX voice pool. Each voice is a heap-allocated sf::Sound
    // because the type is non-copyable; we own and destroy them at shutdown.
    // sf::Sound requires a buffer at construction in SFML 3, so we feed it
    // the menu-music buffer briefly and immediately swap on first play.
    // (Buffer reference is fine because the first playSfx call sets a real
    // one before the voice is started.)
    for (std::size_t i = 0; i < SFX_VOICES; ++i) {
        voices_.push(nullptr);
    }
}

void AudioManager::playSfx(const std::string& soundName) {
    if (muted_) return;
    sf::SoundBuffer& buf = assets_.getSound(soundName);
    sf::Sound*& slot = voices_[nextVoice_];
    if (!slot) {
        slot = new sf::Sound(buf);
    } else {
        slot->stop();
        slot->setBuffer(buf);
    }
    slot->setVolume(effectiveVolume());
    slot->play();
    nextVoice_ = (nextVoice_ + 1) % SFX_VOICES;
}

void AudioManager::playMusic(const std::string& name, bool looping) {
    if (currentMusic_ == name) return;
    if (!currentMusic_.empty()) {
        assets_.getMusic(currentMusic_).stop();
    }
    sf::Music& m = assets_.getMusic(name);
    m.setLooping(looping);
    m.setVolume(effectiveVolume());
    if (!muted_) m.play();
    currentMusic_ = name;
}

void AudioManager::stopMusic() {
    if (!currentMusic_.empty()) {
        assets_.getMusic(currentMusic_).stop();
        currentMusic_.clear();
    }
}

void AudioManager::setMasterVolume(float percent) {
    if (percent < 0.f)   percent = 0.f;
    if (percent > 100.f) percent = 100.f;
    masterPercent_ = percent;
    if (!currentMusic_.empty()) {
        assets_.getMusic(currentMusic_).setVolume(effectiveVolume());
    }
    for (std::size_t i = 0; i < voices_.size(); ++i) {
        if (voices_[i]) voices_[i]->setVolume(effectiveVolume());
    }
}

void AudioManager::setMuted(bool m) {
    muted_ = m;
    setMasterVolume(masterPercent_); // re-applies effective volume
}
