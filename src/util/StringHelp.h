#pragma once

#include <string>
#include "DynArray.h"

// Small string helpers — split / trim / parsing. Kept minimal because the
// course bans <algorithm> and <regex>. Implemented with bare loops so a
// grader can read them at a glance.
namespace strhelp {

// Split `s` on the single character `delim`. Empty fields are preserved
// (e.g. "a||b" splits to {"a","","b"}).
DynArray<std::string> split(const std::string& s, char delim);

// In-place trim of ASCII whitespace from both ends.
void trim(std::string& s);

// Returns lowercased copy. ASCII only.
std::string toLower(const std::string& s);

// Safe int parse. Returns false on overflow / non-numeric input. Leading +/-
// is accepted; surrounding whitespace is not.
bool tryParseInt(const std::string& s, int& out);

// Same for float.
bool tryParseFloat(const std::string& s, float& out);

// Returns true if `s` starts with `prefix`.
bool startsWith(const std::string& s, const std::string& prefix);

} // namespace strhelp
