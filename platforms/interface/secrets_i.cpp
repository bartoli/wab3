// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <platforms/interface/secrets_i.hpp>

#include <stdexcept>

ISecretGenerator::~ISecretGenerator() = default;

void ISecretGenerator::genSecret256(std::span<W3::uint8_t> bytes)
{
    if(bytes.size() != 32)
        throw std::length_error("Expected 32 bytes, but buffer has a different size");

    genSecret256(std::span<W3::uint8_t, 32>{bytes.data(), 32});
}
