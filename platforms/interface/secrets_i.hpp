// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

#include <w3stdint.h>
#include <span>

//Interface for platform specific random secret generation
class ISecretGenerator
{
public:
    virtual ~ISecretGenerator();
    //Generate a 256-bit random secret
    virtual void genSecret256(std::span<W3::uint8_t, 32> bytes) = 0;
    void genSecret256(std::span<W3::uint8_t> bytes);
};