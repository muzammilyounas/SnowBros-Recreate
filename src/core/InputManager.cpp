#include "InputManager.h"

void InputManager::beginFrame() {
    for (unsigned i = 0; i < KEY_COUNT; ++i) {
        prevHeld_[i] = held_[i];
    }
}

void InputManager::onEvent(const sf::Event& event) {
    if (const auto* p = event.getIf<sf::Event::KeyPressed>()) {
        unsigned i = static_cast<unsigned>(p->code);
        if (i < KEY_COUNT) held_[i] = true;
    } else if (const auto* r = event.getIf<sf::Event::KeyReleased>()) {
        unsigned i = static_cast<unsigned>(r->code);
        if (i < KEY_COUNT) held_[i] = false;
    }
}

bool InputManager::isHeld(sf::Keyboard::Key k) const {
    unsigned i = static_cast<unsigned>(k);
    return i < KEY_COUNT && held_[i];
}

bool InputManager::wasJustPressed(sf::Keyboard::Key k) const {
    unsigned i = static_cast<unsigned>(k);
    return i < KEY_COUNT && held_[i] && !prevHeld_[i];
}

bool InputManager::wasJustReleased(sf::Keyboard::Key k) const {
    unsigned i = static_cast<unsigned>(k);
    return i < KEY_COUNT && !held_[i] && prevHeld_[i];
}
