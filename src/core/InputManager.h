#pragma once

#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>

// InputManager turns the stream of SFML key events into a per-frame snapshot
// that gameplay code can poll without caring about event timing.
//
// Usage each frame:
//     input.beginFrame();                       // before the event pump
//     while (auto e = window.pollEvent())       // forward to onEvent
//         input.onEvent(*e);
//     ... gameplay reads isHeld / wasJustPressed ...
class InputManager {
public:
    void beginFrame();
    void onEvent(const sf::Event& event);

    bool isHeld(sf::Keyboard::Key k)         const;
    bool wasJustPressed(sf::Keyboard::Key k) const;
    bool wasJustReleased(sf::Keyboard::Key k) const;

private:
    static constexpr unsigned KEY_COUNT = static_cast<unsigned>(sf::Keyboard::KeyCount);
    bool held_[KEY_COUNT]      = { false };
    bool prevHeld_[KEY_COUNT]  = { false };
};
