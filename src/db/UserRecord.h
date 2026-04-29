#pragma once

#include <string>

// User record — one row in users.txt.
struct UserRecord {
    int          userId        = 0;
    std::string  username;
    std::string  passwordHash;
    std::string  salt;
    std::string  email;
    std::string  createdAt;
};

struct ProgressRecord {
    int          userId        = 0;
    int          currentLevel  = 1;
    int          livesRemaining= 2;
    int          gemCount      = 0;
    int          highScore     = 0;
    std::string  lastUpdated;
};

struct LeaderboardEntry {
    int          entryId       = 0;
    int          userId        = 0;
    std::string  username;
    int          score         = 0;
    int          levelReached  = 1;
    std::string  recordedAt;
};
