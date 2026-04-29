#include "LeaderboardDb.h"

#include <ctime>
#include <sstream>
#include "../util/FileIO.h"
#include "../util/StringHelp.h"

namespace {
std::string nowStamp() {
    std::time_t t = std::time(nullptr);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", std::localtime(&t));
    return buf;
}
}

void LeaderboardDb::load(const std::string& path) {
    path_ = path;
    entries_.clear();
    DynArray<std::string> lines = fileio::readAllLines(path);
    for (std::size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].empty()) continue;
        DynArray<std::string> tok = strhelp::split(lines[i], '|');
        if (tok.size() < 6) continue;
        LeaderboardEntry e;
        strhelp::tryParseInt(tok[0], e.entryId);
        strhelp::tryParseInt(tok[1], e.userId);
        e.username = tok[2];
        strhelp::tryParseInt(tok[3], e.score);
        strhelp::tryParseInt(tok[4], e.levelReached);
        e.recordedAt = tok[5];
        entries_.push(e);
    }
    sortDesc();
}

bool LeaderboardDb::save(const std::string& path) const {
    DynArray<std::string> lines;
    for (std::size_t i = 0; i < entries_.size(); ++i) {
        const LeaderboardEntry& e = entries_[i];
        std::ostringstream oss;
        oss << e.entryId << '|' << e.userId << '|' << e.username
            << '|' << e.score << '|' << e.levelReached << '|' << e.recordedAt;
        lines.push(oss.str());
    }
    return fileio::writeAllLines(path, lines);
}

int LeaderboardDb::nextId() const {
    int m = 0;
    for (std::size_t i = 0; i < entries_.size(); ++i) {
        if (entries_[i].entryId > m) m = entries_[i].entryId;
    }
    return m + 1;
}

void LeaderboardDb::sortDesc() {
    // Insertion sort — small N (top-K only matters).
    for (std::size_t i = 1; i < entries_.size(); ++i) {
        LeaderboardEntry x = entries_[i];
        std::size_t j = i;
        while (j > 0 && entries_[j - 1].score < x.score) {
            entries_[j] = entries_[j - 1];
            --j;
        }
        entries_[j] = x;
    }
}

void LeaderboardDb::submit(const LeaderboardEntry& e) {
    LeaderboardEntry copy = e;
    copy.entryId    = nextId();
    copy.recordedAt = nowStamp();
    entries_.push(copy);
    sortDesc();
    save(path_);
}

DynArray<LeaderboardEntry> LeaderboardDb::topN(std::size_t n) const {
    DynArray<LeaderboardEntry> out;
    for (std::size_t i = 0; i < entries_.size() && i < n; ++i) {
        out.push(entries_[i]);
    }
    return out;
}
