#pragma once

#include "LevelConfig.h"

// LevelLoader — parses one level config from a text file. Format:
//   key=value           header lines
//   platforms=N         followed by N lines of: x y w h
//   enemies=M           followed by M lines of: <type> <variant> <x> <y>
//   # …                 comments
//
// Any unknown key is ignored with a warning, so adding new fields later is
// non-breaking.
class LevelLoader {
public:
    // Parses file at `path` into out. Returns false on I/O failure (file
    // format errors are tolerated — best-effort partial load is acceptable).
    static bool loadFromFile(const std::string& path, LevelConfig& out);
};
