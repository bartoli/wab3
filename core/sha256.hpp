// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

/*!
 * Sha256 implementation
 * 
 * This is a hashing algorithm that turns a stream of bytes into a single 256-bit value
 * 
 * It is easy to check that some data can give a specific result,
 * but it is a hard problem to calculate data that gives a given hash.
 * 
 * TODO :
 * - Add a version calling Intel SHA Ni instruction set,
 *  and auto switch to this one at startup when possible
 */

#include <array>
#include <span>
#include <stdint.h>

//The result of hashing an empty string
constexpr std::array<uint8_t, 32> SHA256_EMPTY_DIGEST{
    0xe3, 0xb0, 0xc4, 0x42, 0x98, 0xfc, 0x1c, 0x14,
    0x9a, 0xfb, 0xf4, 0xc8, 0x99, 0x6f, 0xb9, 0x24,
    0x27, 0xae, 0x41, 0xe4, 0x64, 0x9b, 0x93, 0x4c,
    0xa4, 0x95, 0x99, 0x1b, 0x78, 0x52, 0xb8, 0x55
};

/*!
 * Compute a 256bit SHA256 hash of the input data
 * @param[out] result  the 256-bit hash
 * @param[in] data  input data
 */
constexpr void Sha256(
    std::span<uint8_t, 32> result,
    std::span<const uint8_t> data);

//all the constexpr implementation details
#include "sha256_constexpr.hpp"
