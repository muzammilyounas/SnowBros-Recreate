#include "UserDb.h"

#include <ctime>
#include <sstream>
#include "../util/FileIO.h"
#include "../util/StringHelp.h"
#include "../util/Hash.h"

namespace {

std::string nowStamp() {
    std::time_t t = std::time(nullptr);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", std::localtime(&t));
    return std::string(buf);
}

bool isValidUsername(const std::string& u) {
    if (u.size() < 3 || u.size() > 20) return false;
    for (char c : u) {
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')
               || (c >= '0' && c <= '9') || c == '_';
        if (!ok) return false;
    }
    return true;
}

bool isValidPassword(const std::string& p) {
    if (p.size() < 6 || p.size() > 64) return false;
    for (char c : p) if (c == '|') return false;
    return true;
}

} // namespace

void UserDb::load(const std::string& path) {
    path_ = path;
    users_.clear();
    DynArray<std::string> lines = fileio::readAllLines(path);
    for (std::size_t i = 0; i < lines.size(); ++i) {
        const std::string& line = lines[i];
        if (line.empty()) continue;
        DynArray<std::string> tok = strhelp::split(line, '|');
        if (tok.size() < 6) continue;
        UserRecord r;
        strhelp::tryParseInt(tok[0], r.userId);
        r.username     = tok[1];
        r.passwordHash = tok[2];
        r.salt         = tok[3];
        r.email        = tok[4];
        r.createdAt    = tok[5];
        users_.push(r);
    }
}

bool UserDb::save(const std::string& path) const {
    DynArray<std::string> lines;
    for (std::size_t i = 0; i < users_.size(); ++i) {
        const UserRecord& r = users_[i];
        std::ostringstream oss;
        oss << r.userId << '|' << r.username << '|' << r.passwordHash
            << '|' << r.salt << '|' << r.email << '|' << r.createdAt;
        lines.push(oss.str());
    }
    return fileio::writeAllLines(path, lines);
}

int UserDb::nextId() const {
    int m = 0;
    for (std::size_t i = 0; i < users_.size(); ++i) {
        if (users_[i].userId > m) m = users_[i].userId;
    }
    return m + 1;
}

int UserDb::registerUser(const std::string& username,
                         const std::string& password,
                         const std::string& email,
                         std::string& errorOut) {
    if (!isValidUsername(username)) { errorOut = "Username must be 3-20 alphanumeric/underscore chars."; return 0; }
    if (!isValidPassword(password)) { errorOut = "Password must be 6-64 chars, no '|'."; return 0; }
    if (hasUser(username))         { errorOut = "Username already exists."; return 0; }

    UserRecord r;
    r.userId       = nextId();
    r.username     = username;
    r.salt         = hashutil::makeSalt();
    r.passwordHash = hashutil::passwordHash(password, r.salt);
    r.email        = email;
    r.createdAt    = nowStamp();
    users_.push(r);
    save(path_);
    errorOut.clear();
    return r.userId;
}

int UserDb::login(const std::string& username, const std::string& password) const {
    for (std::size_t i = 0; i < users_.size(); ++i) {
        if (users_[i].username == username) {
            std::string h = hashutil::passwordHash(password, users_[i].salt);
            if (hashutil::secureEquals(h, users_[i].passwordHash)) return users_[i].userId;
            return 0;
        }
    }
    return 0;
}

bool UserDb::hasUser(const std::string& username) const {
    for (std::size_t i = 0; i < users_.size(); ++i) {
        if (users_[i].username == username) return true;
    }
    return false;
}

UserRecord* UserDb::findById(int userId) {
    for (std::size_t i = 0; i < users_.size(); ++i) {
        if (users_[i].userId == userId) return &users_[i];
    }
    return nullptr;
}

const UserRecord* UserDb::findById(int userId) const {
    for (std::size_t i = 0; i < users_.size(); ++i) {
        if (users_[i].userId == userId) return &users_[i];
    }
    return nullptr;
}
