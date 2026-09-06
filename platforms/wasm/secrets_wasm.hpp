// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

#include <platforms/interface/secrets_i.hpp>

// Generates cryptographically secure random bytes in the WebAssembly runtime.
class WasmSecretGenerator : public ISecretGenerator
{
public:
    ~WasmSecretGenerator() override;

    using ISecretGenerator::genSecret256; //Keep other base overloads
    void genSecret256(std::span<W3::uint8_t, 32> bytes) override;
};
