// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <core/sha256.hpp>

#include <array>

#include <gtest/gtest.h>

namespace
{
    struct Sha256TestVector
    {
        std::span<const uint8_t> input;
        std::array<uint8_t, 32> expected;
    };

    constexpr std::array<uint8_t, 0> EMPTY_INPUT{};
    constexpr std::array<uint8_t, 3> ABC_INPUT{'a', 'b', 'c'};
    constexpr std::array<uint8_t, 56> FIPS_INPUT{
        'a', 'b', 'c', 'd', 'b', 'c', 'd', 'e', 'c', 'd', 'e', 'f',
        'd', 'e', 'f', 'g', 'e', 'f', 'g', 'h', 'f', 'g', 'h', 'i',
        'g', 'h', 'i', 'j', 'h', 'i', 'j', 'k', 'i', 'j', 'k', 'l',
        'j', 'k', 'l', 'm', 'k', 'l', 'm', 'n', 'l', 'm', 'n', 'o',
        'm', 'n', 'o', 'p', 'n', 'o', 'p', 'q'};

    constexpr std::array<Sha256TestVector, 3> TEST_VECTORS{{
        {EMPTY_INPUT, {0xe3, 0xb0, 0xc4, 0x42, 0x98, 0xfc, 0x1c, 0x14,
                       0x9a, 0xfb, 0xf4, 0xc8, 0x99, 0x6f, 0xb9, 0x24,
                       0x27, 0xae, 0x41, 0xe4, 0x64, 0x9b, 0x93, 0x4c,
                       0xa4, 0x95, 0x99, 0x1b, 0x78, 0x52, 0xb8, 0x55}},
        {ABC_INPUT, {0xba, 0x78, 0x16, 0xbf, 0x8f, 0x01, 0xcf, 0xea,
                     0x41, 0x41, 0x40, 0xde, 0x5d, 0xae, 0x22, 0x23,
                     0xb0, 0x03, 0x61, 0xa3, 0x96, 0x17, 0x7a, 0x9c,
                     0xb4, 0x10, 0xff, 0x61, 0xf2, 0x00, 0x15, 0xad}},
        {FIPS_INPUT, {0x24, 0x8d, 0x6a, 0x61, 0xd2, 0x06, 0x38, 0xb8,
                      0xe5, 0xc0, 0x26, 0x93, 0x0c, 0x3e, 0x60, 0x39,
                      0xa3, 0x3c, 0xe4, 0x59, 0x64, 0xff, 0x21, 0x67,
                      0xf6, 0xec, 0xed, 0xd4, 0x19, 0xdb, 0x06, 0xc1}}
    }};

    constexpr bool sha256Matches(const Sha256TestVector& vector)
    {
        std::array<uint8_t, 32> result{};
        Sha256(result, vector.input);

        return result == vector.expected;
    }

    static_assert(sha256Matches(TEST_VECTORS[0]));
    static_assert(sha256Matches(TEST_VECTORS[1]));
    static_assert(sha256Matches(TEST_VECTORS[2]));
    static_assert(SHA256_EMPTY_DIGEST == TEST_VECTORS[0].expected);
} // namespace

TEST(Sha256, MatchesKnownTestVectors)
{
    for (const Sha256TestVector& vector : TEST_VECTORS)
    {
        std::array<uint8_t, 32> result{};
        Sha256(result, vector.input);

        EXPECT_EQ(result, vector.expected);
    }
}
