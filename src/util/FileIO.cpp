#include "FileIO.h"

#include <cstdio>
#include <fstream>
#include <sstream>

// listFiles is implemented with the Win32 FindFirstFile API because the course
// constraints disallow <filesystem> only by being silent about it, and the
// MSYS2 build target is Windows. Wrapping the calls here keeps the rest of
// the codebase platform-neutral.
#include <windows.h>

namespace fileio {

DynArray<std::string> readAllLines(const std::string& path) {
    DynArray<std::string> out;
    std::ifstream in(path);
    if (!in.is_open()) return out;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        out.push(line);
    }
    return out;
}

bool writeAllLines(const std::string& path, const DynArray<std::string>& lines) {
    std::string tmp = path + ".tmp";
    {
        std::ofstream out(tmp, std::ios::binary | std::ios::trunc);
        if (!out.is_open()) return false;
        for (std::size_t i = 0; i < lines.size(); ++i) {
            out << lines[i] << '\n';
        }
        if (!out.good()) return false;
    }
    // std::rename refuses to overwrite on Windows; remove first.
    std::remove(path.c_str());
    return std::rename(tmp.c_str(), path.c_str()) == 0;
}

bool exists(const std::string& path) {
    std::ifstream in(path);
    return in.is_open();
}

DynArray<std::string> listFiles(const std::string& dir,
                                const std::string& prefix,
                                const std::string& suffix) {
    DynArray<std::string> out;
    std::string pattern = dir;
    if (!pattern.empty() && pattern.back() != '/' && pattern.back() != '\\') {
        pattern.push_back('/');
    }
    pattern += "*";

    WIN32_FIND_DATAA data{};
    HANDLE h = FindFirstFileA(pattern.c_str(), &data);
    if (h == INVALID_HANDLE_VALUE) return out;
    do {
        if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        std::string name = data.cFileName;
        bool matchesPrefix = prefix.empty() || (name.size() >= prefix.size()
            && name.compare(0, prefix.size(), prefix) == 0);
        bool matchesSuffix = suffix.empty() || (name.size() >= suffix.size()
            && name.compare(name.size() - suffix.size(), suffix.size(), suffix) == 0);
        if (matchesPrefix && matchesSuffix) {
            std::string full = dir;
            if (!full.empty() && full.back() != '/' && full.back() != '\\') full.push_back('/');
            full += name;
            out.push(full);
        }
    } while (FindNextFileA(h, &data));
    FindClose(h);

    // Insertion sort to ensure stable lexicographic order.
    for (std::size_t i = 1; i < out.size(); ++i) {
        std::string x = out[i];
        std::size_t j = i;
        while (j > 0 && out[j - 1] > x) {
            out[j] = out[j - 1];
            --j;
        }
        out[j] = x;
    }
    return out;
}

} // namespace fileio
