#pragma once

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Font.hpp>
#include <string>
#include "../util/DynArray.h"

// Menu — keyboard-driven vertical list of selectable items. Each menu state
// owns one and pushes labels by index; arrow keys move the cursor; Enter
// fires onSelect(index).
class Menu {
public:
    void setItems(const DynArray<std::string>& items);
    void clear();
    int  selected() const { return selected_; }
    int  size()     const { return static_cast<int>(items_.size()); }

    void moveUp();
    void moveDown();

    void draw(sf::RenderWindow& window, sf::Font& font,
              float originX, float originY, unsigned itemSize,
              sf::Color normal, sf::Color highlight) const;

private:
    DynArray<std::string> items_;
    int                   selected_ = 0;
};
