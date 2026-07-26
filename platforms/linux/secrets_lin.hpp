// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

#include <platforms/interface/secrets_i.hpp>

/*
Implementation of secret generation interface for windows platform
Uses the platform's native secret generation methods
*/
class LinSecretGenerator : public ISecretGenerator
{
public:
    ~LinSecretGenerator() override;

    using ISecretGenerator::genSecret256; //Keep other base overloads
    void genSecret256(std::span<uint8_t, 32> bytes) override;
};