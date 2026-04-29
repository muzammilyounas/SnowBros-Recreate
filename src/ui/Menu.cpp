#include "Menu.h"

#include <SFML/Graphics/Text.hpp>

void Menu::setItems(const DynArray<std::string>& items) {
    items_ = items;
    if (selected_ >= int(items_.size())) selected_ = items_.size() > 0 ? int(items_.size()) - 1 : 0;
}

void Menu::clear() { items_.clear(); selected_ = 0; }

void Menu::moveUp()   { if (selected_ > 0) --selected_; else if (size() > 0) selected_ = size() - 1; }
void Menu::moveDown() { if (selected_ + 1 < size()) ++selected_; else selected_ = 0; }

void Menu::draw(sf::RenderWindow& window, sf::Font& font,
                float originX, float originY, unsigned itemSize,
                sf::Color normal, sf::Color highlight) const {
    for (std::size_t i = 0; i < items_.size(); ++i) {
        sf::Text t(font, items_[i], itemSize);
        t.setPosition({ originX, originY + float(i) * (itemSize + 6) });
        t.setFillColor(int(i) == selected_ ? highlight : normal);
        if (int(i) == selected_) {
            sf::Text caret(font, ">", itemSize);
            caret.setPosition({ originX - 22.f, originY + float(i) * (itemSize + 6) });
            caret.setFillColor(highlight);
            window.draw(caret);
        }
        window.draw(t);
    }
}
