#pragma once

#include <string>
#include "../util/DynArray.h"

// LevelRegistry — discovers level files at runtime. Adding levels 11-20 is a
// matter of dropping more `level_NN.txt` files into data/levels/. There is
// NO `MAX_LEVELS` constant in code — count comes purely from this scan.
class LevelRegistry {
public:
    void scan(const std::string& dir);
    std::size_t count() const { return paths_.size(); }
    const std::string& path(std::size_t i) const { return paths_[i]; }

private:
    DynArray<std::string> paths_;
};
