// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <platforms/wasm/secrets_wasm.hpp>

#include <stdexcept>
#include <sys/random.h>

WasmSecretGenerator::~WasmSecretGenerator() = default;

void WasmSecretGenerator::genSecret256(std::span<W3::uint8_t, 32> bytes)
{
    if (getentropy(bytes.data(), bytes.size()) != 0)
        throw std::runtime_error("Could not generate secure random bytes");
}
