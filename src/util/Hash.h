#pragma once

#include <string>
#include <cstdint>

// Demo-grade password hashing for the academic project.
//
// !!! NOT for production use !!!
//
// FNV-1a 64-bit applied repeatedly over (salt || plain || digest_so_far) for
// `rounds` iterations. With a per-user 16-byte random salt this is enough to
// resist accidentally-readable passwords on disk and dictionary attacks at
// the scale of a class roster. Real systems must use bcrypt/argon2/scrypt.
namespace hashutil {

// Hash a plain-text password. Returns the 16-character hex digest.
std::string passwordHash(const std::string& plain,
                         const std::string& saltHex,
                         std::uint32_t rounds = 10000);

// Generate a random 16-byte salt as a 32-character hex string.
// Uses Rng under the hood, so seed Rng once at startup.
std::string makeSalt();

// Constant-time string compare (avoids timing leaks on the hash check).
bool secureEquals(const std::string& a, const std::string& b);

} // namespace hashutil
