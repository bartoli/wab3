// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <platforms/windows/secrets_win.hpp>

#include <stdexcept>
#include <Windows.h>
#include <bcrypt.h> // Bcrypt.lib

W32SecretGenerator::~W32SecretGenerator() = default;

void W32SecretGenerator::genSecret256(std::span<W3::uint8_t, 32> bytes)
{
    auto status = BCryptGenRandom(nullptr, bytes.data(), 32, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    if (!BCRYPT_SUCCESS(status))
        throw std::invalid_argument("Invalid BCrypt arguments");
}