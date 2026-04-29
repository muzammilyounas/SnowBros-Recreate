#pragma once

#include "UserRecord.h"
#include "../util/DynArray.h"

class ProgressDb {
public:
    void load(const std::string& path);
    bool save(const std::string& path) const;

    ProgressRecord* findOrCreate(int userId);
    const ProgressRecord* find(int userId) const;
    void upsert(const ProgressRecord& r);

    std::size_t count() const { return rows_.size(); }
    const ProgressRecord& at(std::size_t i) const { return rows_[i]; }

private:
    DynArray<ProgressRecord> rows_;
    std::string              path_;
};
