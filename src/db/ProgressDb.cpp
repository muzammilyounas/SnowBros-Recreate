#include "ProgressDb.h"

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

void ProgressDb::load(const std::string& path) {
    path_ = path;
    rows_.clear();
    DynArray<std::string> lines = fileio::readAllLines(path);
    for (std::size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].empty()) continue;
        DynArray<std::string> tok = strhelp::split(lines[i], '|');
        if (tok.size() < 6) continue;
        ProgressRecord r;
        strhelp::tryParseInt(tok[0], r.userId);
        strhelp::tryParseInt(tok[1], r.currentLevel);
        strhelp::tryParseInt(tok[2], r.livesRemaining);
        strhelp::tryParseInt(tok[3], r.gemCount);
        strhelp::tryParseInt(tok[4], r.highScore);
        r.lastUpdated = tok[5];
        rows_.push(r);
    }
}

bool ProgressDb::save(const std::string& path) const {
    DynArray<std::string> lines;
    for (std::size_t i = 0; i < rows_.size(); ++i) {
        const ProgressRecord& r = rows_[i];
        std::ostringstream oss;
        oss << r.userId << '|' << r.currentLevel << '|' << r.livesRemaining
            << '|' << r.gemCount << '|' << r.highScore << '|' << r.lastUpdated;
        lines.push(oss.str());
    }
    return fileio::writeAllLines(path, lines);
}

ProgressRecord* ProgressDb::findOrCreate(int userId) {
    for (std::size_t i = 0; i < rows_.size(); ++i) {
        if (rows_[i].userId == userId) return &rows_[i];
    }
    ProgressRecord r;
    r.userId = userId;
    r.lastUpdated = nowStamp();
    rows_.push(r);
    return &rows_[rows_.size() - 1];
}

const ProgressRecord* ProgressDb::find(int userId) const {
    for (std::size_t i = 0; i < rows_.size(); ++i) {
        if (rows_[i].userId == userId) return &rows_[i];
    }
    return nullptr;
}

void ProgressDb::upsert(const ProgressRecord& r) {
    for (std::size_t i = 0; i < rows_.size(); ++i) {
        if (rows_[i].userId == r.userId) {
            rows_[i] = r;
            rows_[i].lastUpdated = nowStamp();
            save(path_);
            return;
        }
    }
    ProgressRecord copy = r;
    copy.lastUpdated = nowStamp();
    rows_.push(copy);
    save(path_);
}
