#pragma once

#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Audio/SoundBuffer.hpp>
#include <SFML/Audio/Music.hpp>

#include <string>
#include "../util/DynArray.h"

// AssetManager owns every long-lived rendering / audio resource. Stored by
// raw pointer so DynArray reallocation never invalidates references that
// sprites or sounds hold to the underlying SFML object.
//
// Loading is lazy: getTexture/getFont/etc. load the file on first request
// and cache the result. AssetManager::loadCommon() can be called at startup
// to pre-warm the cache for the assets used every frame.
class AssetManager {
public:
    AssetManager();
    ~AssetManager();

    AssetManager(const AssetManager&)            = delete;
    AssetManager& operator=(const AssetManager&) = delete;

    // Resolve `name` against the assets/images/ directory. Pixel-art smoothing
    // is always disabled to avoid a blurred look when scaled up.
    sf::Texture&      getTexture(const std::string& name);
    sf::Font&         getFont(const std::string& name);
    sf::SoundBuffer&  getSound(const std::string& name);
    sf::Music&        getMusic(const std::string& name);

    // Hint for whether a texture has been loaded already (debug HUD only).
    std::size_t textureCount() const { return textures_.size(); }

private:
    template <typename T>
    struct Named {
        std::string name;
        T*          asset;
    };

    DynArray<Named<sf::Texture>>     textures_;
    DynArray<Named<sf::Font>>        fonts_;
    DynArray<Named<sf::SoundBuffer>> sounds_;
    DynArray<Named<sf::Music>>       music_;
};
