#include "Hash.h"

#include "Rng.h"

namespace hashutil {

namespace {
constexpr std::uint64_t FNV_OFFSET = 0xcbf29ce484222325ULL;
constexpr std::uint64_t FNV_PRIME  = 0x00000100000001b3ULL;

std::uint64_t fnv1a(const char* data, std::size_t len, std::uint64_t seed) {
    std::uint64_t h = seed;
    for (std::size_t i = 0; i < len; ++i) {
        h ^= static_cast<std::uint8_t>(data[i]);
        h *= FNV_PRIME;
    }
    return h;
}

std::string toHex(std::uint64_t v) {
    static const char* digits = "0123456789abcdef";
    std::string out(16, '0');
    for (int i = 15; i >= 0; --i) {
        out[i] = digits[v & 0xF];
        v >>= 4;
    }
    return out;
}
} // namespace

std::string passwordHash(const std::string& plain,
                         const std::string& saltHex,
                         std::uint32_t rounds) {
    std::uint64_t h = fnv1a(saltHex.data(), saltHex.size(), FNV_OFFSET);
    h = fnv1a(plain.data(), plain.size(), h);
    for (std::uint32_t i = 0; i < rounds; ++i) {
        char buf[8];
        std::uint64_t v = h;
        for (int b = 0; b < 8; ++b) { buf[b] = static_cast<char>(v & 0xFF); v >>= 8; }
        h = fnv1a(buf, 8, h);
    }
    return toHex(h);
}

std::string makeSalt() {
    static const char* hex = "0123456789abcdef";
    std::string s(32, '0');
    for (int i = 0; i < 32; ++i) {
        s[i] = hex[Rng::intRange(0, 15)];
    }
    return s;
}

bool secureEquals(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    unsigned diff = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        diff |= static_cast<unsigned>(a[i] ^ b[i]);
    }
    return diff == 0;
}

} // namespace hashutil
