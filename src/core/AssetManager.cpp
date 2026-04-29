#include "AssetManager.h"

#include <iostream>
#include <stdexcept>

namespace {

// Helper that searches a Named<T> array by name and returns the cached asset
// or nullptr if absent. We don't have std::map, but linear scans over small
// asset tables are fine.
template <typename T>
T* findCached(DynArray<typename AssetManager::template Named<T>>& list,
              const std::string& name) {
    for (std::size_t i = 0; i < list.size(); ++i) {
        if (list[i].name == name) return list[i].asset;
    }
    return nullptr;
}

std::string textureRoot() { return std::string("assets/images/"); }
std::string fontRoot()    { return std::string("assets/fonts/"); }
std::string soundRoot()   { return std::string("assets/sounds/"); }
std::string musicRoot()   { return std::string("assets/sounds/"); }

} // namespace

AssetManager::AssetManager() = default;

AssetManager::~AssetManager() {
    for (std::size_t i = 0; i < textures_.size(); ++i) delete textures_[i].asset;
    for (std::size_t i = 0; i < fonts_.size();    ++i) delete fonts_[i].asset;
    for (std::size_t i = 0; i < sounds_.size();   ++i) delete sounds_[i].asset;
    for (std::size_t i = 0; i < music_.size();    ++i) delete music_[i].asset;
}

sf::Texture& AssetManager::getTexture(const std::string& name) {
    for (std::size_t i = 0; i < textures_.size(); ++i) {
        if (textures_[i].name == name) return *textures_[i].asset;
    }
    auto* tex = new sf::Texture();
    if (!tex->loadFromFile(textureRoot() + name)) {
        std::cerr << "[AssetManager] Failed to load texture: " << name << "\n";
    }
    tex->setSmooth(false); // crisp pixel art
    textures_.push({ name, tex });
    return *tex;
}

sf::Font& AssetManager::getFont(const std::string& name) {
    for (std::size_t i = 0; i < fonts_.size(); ++i) {
        if (fonts_[i].name == name) return *fonts_[i].asset;
    }
    auto* fnt = new sf::Font();
    if (!fnt->openFromFile(fontRoot() + name)) {
        std::cerr << "[AssetManager] Failed to load font: " << name << "\n";
    }
    fonts_.push({ name, fnt });
    return *fnt;
}

sf::SoundBuffer& AssetManager::getSound(const std::string& name) {
    for (std::size_t i = 0; i < sounds_.size(); ++i) {
        if (sounds_[i].name == name) return *sounds_[i].asset;
    }
    auto* buf = new sf::SoundBuffer();
    if (!buf->loadFromFile(soundRoot() + name)) {
        std::cerr << "[AssetManager] Failed to load sound: " << name << "\n";
    }
    sounds_.push({ name, buf });
    return *buf;
}

sf::Music& AssetManager::getMusic(const std::string& name) {
    for (std::size_t i = 0; i < music_.size(); ++i) {
        if (music_[i].name == name) return *music_[i].asset;
    }
    auto* m = new sf::Music();
    if (!m->openFromFile(musicRoot() + name)) {
        std::cerr << "[AssetManager] Failed to open music: " << name << "\n";
    }
    music_.push({ name, m });
    return *m;
}
