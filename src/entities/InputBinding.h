#pragma once

#include <SFML/Window/Keyboard.hpp>

// Per-player keyboard binding. Two static defaults are provided for the
// solo and 2P co-op cases; SettingsState can override these per user.
struct InputBinding {
    sf::Keyboard::Key left      = sf::Keyboard::Key::A;
    sf::Keyboard::Key right     = sf::Keyboard::Key::D;
    sf::Keyboard::Key jump      = sf::Keyboard::Key::W;
    sf::Keyboard::Key throwBall = sf::Keyboard::Key::Space;
};

inline InputBinding keyboardP1() {
    return {
        sf::Keyboard::Key::A,
        sf::Keyboard::Key::D,
        sf::Keyboard::Key::W,
        sf::Keyboard::Key::Space
    };
}

inline InputBinding keyboardP2() {
    return {
        sf::Keyboard::Key::Numpad4,
        sf::Keyboard::Key::Numpad6,
        sf::Keyboard::Key::Numpad8,
        sf::Keyboard::Key::Numpad0
    };
}
