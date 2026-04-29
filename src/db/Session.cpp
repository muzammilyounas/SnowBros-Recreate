#include "Session.h"

#include <sys/stat.h>
#include <direct.h>

namespace {
void ensureDir(const char* path) {
    struct stat st;
    if (stat(path, &st) != 0) _mkdir(path);
}
}

void Session::load() {
    ensureDir("data");
    ensureDir("data/levels");
    users_.load("data/users.txt");
    progress_.load("data/progress.txt");
    leaderboard_.load("data/leaderboard.txt");
}

void Session::save() {
    users_.save("data/users.txt");
    progress_.save("data/progress.txt");
    leaderboard_.save("data/leaderboard.txt");
}
