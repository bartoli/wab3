// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <platforms/linux/secrets_lin.hpp>

#include <stdexcept>
#include <sys/random.h>

LinSecretGenerator::~LinSecretGenerator() = default;

void LinSecretGenerator::genSecret256(std::span<W3::uint8_t, 32> bytes)
{
    size_t offset = 0;

    //multiple calls, one call does not guarantee filling all bytes
    while (offset < bytes.size()) {
        ssize_t result = getrandom(
            bytes.data() + offset,
            bytes.size() - offset,
            0
        );

        if (result < 0) {
            if (errno == EINTR)
                continue;

            throw std::length_error("Could not generate enough random bytes");
        }

        offset += static_cast<size_t>(result);
    }
}