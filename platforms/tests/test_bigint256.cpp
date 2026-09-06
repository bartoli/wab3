// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <core/bigint256.hpp>

#include <limits>

#include <gtest/gtest.h>

constexpr biguint256 constexpr_value{42};
constexpr biguint256 constexpr_copy{constexpr_value};
constexpr biguint256 constexpr_literal = "340282366920938463463374607431768211456"_u256;
constexpr biguint256 constexpr_hex_literal = "0x100000000000000000000000000000000"_ux256;
constexpr biguint256 constexpr_parts{4, 3, 2, 1};

static_assert(constexpr_value.d == std::array<W3::uint64_t, 4>{42, 0, 0, 0});
static_assert(constexpr_copy.d == constexpr_value.d);
static_assert(constexpr_literal.d == std::array<W3::uint64_t, 4>{0, 0, 1, 0});
static_assert(constexpr_hex_literal.d == std::array<W3::uint64_t, 4>{0, 0, 1, 0});
static_assert(constexpr_parts.d == std::array<W3::uint64_t, 4>{1, 2, 3, 4});

TEST(Biguint256, AdditionPropagatesCarryAcrossLimbs)
{
    // we add 1 to a member with max value on lower limbs,
    // and expect the carry to have been propagated to the next limb
    
    biguint256 lhs{};
    lhs.d = {std::numeric_limits<W3::uint64_t>::max(),
             std::numeric_limits<W3::uint64_t>::max(), 0, 0};

    biguint256 rhs{};
    rhs.d = {1, 0, 0, 0};

    const biguint256 result = lhs + rhs;

    EXPECT_EQ(result.d, (std::array<W3::uint64_t, 4>{0, 0, 1, 0}));
}

TEST(Biguint256, AdditionWrapsAt256Bits)
{
    // max + 1 overflows to min value

    biguint256 lhs{};
    lhs.d.fill(std::numeric_limits<W3::uint64_t>::max());

    biguint256 rhs{};
    rhs.d[0] = 1;

    const biguint256 result = lhs + rhs;

    EXPECT_EQ(result.d, (std::array<W3::uint64_t, 4>{}));
}

TEST(Biguint256, AdditionWithUint64PropagatesCarry)
{
    // propagateCarry test when rhs is an intrinsic int

    biguint256 lhs{};
    lhs.d = {std::numeric_limits<W3::uint64_t>::max(), 0, 0, 0};

    const biguint256 result = lhs + W3::uint64_t{1};

    EXPECT_EQ(result.d, (std::array<W3::uint64_t, 4>{0, 1, 0, 0}));
}

TEST(Biguint256, MultiplicationCarriesAcrossLimbs)
{
    biguint256 lhs{};
    lhs.d[1] = 1;

    biguint256 rhs{};
    rhs.d[1] = 1;

    const biguint256 result = lhs * rhs;

    EXPECT_EQ(result.d, (std::array<W3::uint64_t, 4>{0, 0, 1, 0}));
}

TEST(Biguint256, MultiplicationWrapsAt256Bits)
{
    biguint256 lhs{};
    lhs.d.fill(std::numeric_limits<W3::uint64_t>::max());

    const biguint256 result = lhs * W3::uint64_t{2};

    EXPECT_EQ(result.d, (std::array<W3::uint64_t, 4>{
        std::numeric_limits<W3::uint64_t>::max() - 1,
        std::numeric_limits<W3::uint64_t>::max(),
        std::numeric_limits<W3::uint64_t>::max(),
        std::numeric_limits<W3::uint64_t>::max()
    }));
}
