// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

#include <cstdint>
#include <span>

//Interface for platform specific random secret generation
class ISecretGenerator
{
public:
    virtual ~ISecretGenerator();
    //Generate a 256-bit random secret
    virtual void genSecret256(std::span<uint8_t, 32> bytes) = 0;
    void genSecret256(std::span<uint8_t> bytes);
};