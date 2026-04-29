#pragma once

#include "UserRecord.h"
#include "UserDb.h"
#include "ProgressDb.h"
#include "LeaderboardDb.h"

// Session — the central glue between authentication and gameplay. Loaded
// once at app startup; states query it for the current user, character
// selection, and DB access.
class Session {
public:
    void load();
    void save();

    int  userId() const { return userId_; }
    const std::string& username() const { return username_; }
    bool isLoggedIn() const { return userId_ != 0; }

    void login(int userId, const std::string& username) {
        userId_ = userId; username_ = username;
    }
    void logout() { userId_ = 0; username_.clear(); }

    int  characterIdP1() const { return charP1_; }
    int  characterIdP2() const { return charP2_; }
    bool isMultiplayer() const { return multi_; }
    void setSelection(int p1, int p2, bool multi) { charP1_ = p1; charP2_ = p2; multi_ = multi; }

    UserDb&         users()       { return users_; }
    ProgressDb&     progress()    { return progress_; }
    LeaderboardDb&  leaderboard() { return leaderboard_; }

private:
    int          userId_ = 0;
    std::string  username_;
    int          charP1_ = 0;
    int          charP2_ = 1;
    bool         multi_  = false;

    UserDb         users_;
    ProgressDb     progress_;
    LeaderboardDb  leaderboard_;
};
