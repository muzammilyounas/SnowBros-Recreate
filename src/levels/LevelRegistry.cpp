#include "LevelRegistry.h"

#include "../util/FileIO.h"

void LevelRegistry::scan(const std::string& dir) {
    paths_ = fileio::listFiles(dir, "level_", ".txt");
}
