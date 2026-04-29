#include "StringHelp.h"

#include <sstream>

namespace strhelp {

DynArray<std::string> split(const std::string& s, char delim) {
    DynArray<std::string> out;
    std::string current;
    for (char c : s) {
        if (c == delim) {
            out.push(current);
            current.clear();
        } else {
            current.push_back(c);
        }
    }
    out.push(current);
    return out;
}

static bool isWs(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

void trim(std::string& s) {
    std::size_t start = 0;
    while (start < s.size() && isWs(s[start])) ++start;
    std::size_t end = s.size();
    while (end > start && isWs(s[end - 1])) --end;
    s = s.substr(start, end - start);
}

std::string toLower(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (c >= 'A' && c <= 'Z') out.push_back(static_cast<char>(c + ('a' - 'A')));
        else out.push_back(c);
    }
    return out;
}

bool tryParseInt(const std::string& s, int& out) {
    if (s.empty()) return false;
    std::istringstream iss(s);
    int v = 0;
    iss >> v;
    if (iss.fail()) return false;
    char trailing = 0;
    iss >> trailing;
    if (!iss.eof() && !iss.fail()) return false;
    out = v;
    return true;
}

bool tryParseFloat(const std::string& s, float& out) {
    if (s.empty()) return false;
    std::istringstream iss(s);
    float v = 0.f;
    iss >> v;
    if (iss.fail()) return false;
    char trailing = 0;
    iss >> trailing;
    if (!iss.eof() && !iss.fail()) return false;
    out = v;
    return true;
}

bool startsWith(const std::string& s, const std::string& prefix) {
    if (prefix.size() > s.size()) return false;
    for (std::size_t i = 0; i < prefix.size(); ++i) {
        if (s[i] != prefix[i]) return false;
    }
    return true;
}

} // namespace strhelp
