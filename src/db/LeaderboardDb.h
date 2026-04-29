#pragma once

#include "UserRecord.h"
#include "../util/DynArray.h"

class LeaderboardDb {
public:
    void load(const std::string& path);
    bool save(const std::string& path) const;

    void submit(const LeaderboardEntry& e);

    std::size_t count() const { return entries_.size(); }
    const LeaderboardEntry& at(std::size_t i) const { return entries_[i]; }

    // Top-N copy, sorted by score desc.
    DynArray<LeaderboardEntry> topN(std::size_t n) const;

private:
    void sortDesc();
    int  nextId() const;

    DynArray<LeaderboardEntry> entries_;
    std::string                path_;
};
