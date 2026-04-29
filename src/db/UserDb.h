#pragma once

#include "UserRecord.h"
#include "../util/DynArray.h"

// UserDb — pipe-delimited persistence of user accounts. Linear-scan
// lookups are fine at the expected scale (a class roster).
//
// File format: data/users.txt
//   user_id|username|password_hash|salt|email|created_at
class UserDb {
public:
    void load(const std::string& path);
    bool save(const std::string& path) const;

    // Returns 0 if username exists or input is invalid (caller can ask why).
    int registerUser(const std::string& username,
                     const std::string& password,
                     const std::string& email,
                     std::string& errorOut);

    // Returns user_id on success, 0 on auth failure.
    int login(const std::string& username, const std::string& password) const;

    bool        hasUser(const std::string& username) const;
    UserRecord* findById(int userId);
    const UserRecord* findById(int userId) const;

    std::size_t count() const { return users_.size(); }
    const UserRecord& at(std::size_t i) const { return users_[i]; }

private:
    int nextId() const;

    DynArray<UserRecord> users_;
    std::string          path_;
};
