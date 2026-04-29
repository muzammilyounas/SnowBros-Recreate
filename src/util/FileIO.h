#pragma once

#include <string>
#include "DynArray.h"

// Minimal file I/O wrappers that return our own DynArray instead of
// std::vector. All save/load paths go through these so the file format
// conventions live in exactly one place.
namespace fileio {

// Read every line of a UTF-8 text file. Trailing newlines are stripped.
// Returns an empty array if the file cannot be opened — callers must decide
// whether that is an error or a "file does not exist yet" case.
DynArray<std::string> readAllLines(const std::string& path);

// Atomic-ish write: writes to path + ".tmp" then renames over the original.
// On failure the original is left untouched. Returns true on success.
bool writeAllLines(const std::string& path, const DynArray<std::string>& lines);

// Test whether a file exists and is readable.
bool exists(const std::string& path);

// List files in directory `dir` matching the prefix and suffix (e.g.
// prefix="level_", suffix=".txt"). Result is sorted lexicographically by
// the OS scan order — caller must not depend on it for correctness, only
// for stable ordering of level files.
DynArray<std::string> listFiles(const std::string& dir,
                                const std::string& prefix,
                                const std::string& suffix);

} // namespace fileio
