#include "SpriteSheet.h"

#include <iostream>
#include "FileIO.h"
#include "StringHelp.h"

SpriteSheet& SpriteSheet::instance() {
    static SpriteSheet s;
    return s;
}

void SpriteSheet::loadAll(const std::string& dir) {
    sheets_.clear();
    DynArray<std::string> files = fileio::listFiles(dir, "", ".frames");
    for (std::size_t i = 0; i < files.size(); ++i) {
        const std::string& path = files[i];
        // Derive sheet name: trim dir prefix, replace ".frames" with ".png".
        std::size_t slash = path.find_last_of("/\\");
        std::string base = (slash == std::string::npos) ? path : path.substr(slash + 1);
        std::size_t dot = base.find_last_of('.');
        std::string sheetName = (dot == std::string::npos ? base : base.substr(0, dot)) + ".png";

        Sheet s;
        s.name = sheetName;
        DynArray<std::string> lines = fileio::readAllLines(path);
        for (std::size_t k = 0; k < lines.size(); ++k) {
            std::string line = lines[k];
            strhelp::trim(line);
            if (line.empty() || line[0] == '#') continue;
            DynArray<std::string> tok = strhelp::split(line, ' ');
            if (tok.size() < 4) continue;
            int x = 0, y = 0, w = 0, h = 0;
            strhelp::tryParseInt(tok[0], x);
            strhelp::tryParseInt(tok[1], y);
            strhelp::tryParseInt(tok[2], w);
            strhelp::tryParseInt(tok[3], h);
            if (w <= 0 || h <= 0) continue;
            sf::IntRect r;
            r.position = { x, y };
            r.size     = { w, h };
            s.frames.push(r);
        }
        sheets_.push(std::move(s));
        std::cout << "[SpriteSheet] " << sheetName << ": "
                  << sheets_[sheets_.size() - 1].frames.size() << " frames\n";
    }
}

const SpriteSheet::Sheet* SpriteSheet::findSheet(const std::string& sheetPng) const {
    for (std::size_t i = 0; i < sheets_.size(); ++i) {
        if (sheets_[i].name == sheetPng) return &sheets_[i];
    }
    return nullptr;
}

bool SpriteSheet::hasFrame(const std::string& sheetPng, std::size_t index) const {
    const Sheet* s = findSheet(sheetPng);
    return s && index < s->frames.size();
}

sf::IntRect SpriteSheet::frame(const std::string& sheetPng, std::size_t index) const {
    const Sheet* s = findSheet(sheetPng);
    if (!s || index >= s->frames.size()) {
        sf::IntRect zero;
        zero.position = { 0, 0 };
        zero.size     = { 0, 0 };
        return zero;
    }
    return s->frames[index];
}

std::size_t SpriteSheet::frameCount(const std::string& sheetPng) const {
    const Sheet* s = findSheet(sheetPng);
    return s ? s->frames.size() : 0;
}
