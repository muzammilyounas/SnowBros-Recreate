#!/usr/bin/env bash
# Snow Bros — primary build script.
# Compiles all .cpp under src/ into a single executable using g++ + SFML 3.
# Designed for MSYS2 UCRT64 on Windows. For other shells/toolchains see
# CMakeLists.txt or Makefile.

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$SCRIPT_DIR"

CXX="${CXX:-g++}"
OUT="${OUT:-SnowBros.exe}"
BUILD_DIR="${BUILD_DIR:-build}"

mkdir -p "$BUILD_DIR"

# Collect every .cpp under src/ — works recursively, no manual list to keep in sync.
mapfile -t SOURCES < <(find src -name "*.cpp" | sort)

if [ "${#SOURCES[@]}" -eq 0 ]; then
    echo "No source files found under src/." >&2
    exit 1
fi

CXXFLAGS=(
    -std=c++17
    -Wall -Wextra -Wpedantic
    -Wno-unused-parameter
    -O2
    -Isrc
)

LDFLAGS=(
    -lsfml-graphics
    -lsfml-window
    -lsfml-audio
    -lsfml-system
)

echo "Compiling ${#SOURCES[@]} source files..."
"$CXX" "${CXXFLAGS[@]}" "${SOURCES[@]}" -o "$OUT" "${LDFLAGS[@]}"
echo "Built: $OUT"
