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
constexpr biguint256 SMALLER_VALUE{0, 0, 0, 1};
constexpr biguint256 LARGER_VALUE{0, 0, 1, 0};

static_assert(constexpr_value.d == std::array<W3::uint64_t, 4>{42, 0, 0, 0});
static_assert(constexpr_copy.d == constexpr_value.d);
static_assert(constexpr_literal.d == std::array<W3::uint64_t, 4>{0, 0, 1, 0});
static_assert(constexpr_hex_literal.d == std::array<W3::uint64_t, 4>{0, 0, 1, 0});
static_assert(constexpr_parts.d == std::array<W3::uint64_t, 4>{1, 2, 3, 4});
static_assert(SMALLER_VALUE < LARGER_VALUE);
static_assert(SMALLER_VALUE <= SMALLER_VALUE);
static_assert(LARGER_VALUE > SMALLER_VALUE);
static_assert(LARGER_VALUE >= LARGER_VALUE);
static_assert((LARGER_VALUE - SMALLER_VALUE).d == std::array<W3::uint64_t, 4>{
    std::numeric_limits<W3::uint64_t>::max(), 0, 0, 0
});
static_assert((biguint256{} - W3::uint64_t{1}).d == std::array<W3::uint64_t, 4>{
    std::numeric_limits<W3::uint64_t>::max(),
    std::numeric_limits<W3::uint64_t>::max(),
    std::numeric_limits<W3::uint64_t>::max(),
    std::numeric_limits<W3::uint64_t>::max()
});

TEST(Biguint256, Addition)
{
    {
        // Adding 1 to maxed lower limbs propagates the carry to the next limb.
        biguint256 lhs{};
        lhs.d = {std::numeric_limits<W3::uint64_t>::max(),
                 std::numeric_limits<W3::uint64_t>::max(), 0, 0};

        biguint256 rhs{};
        rhs.d = {1, 0, 0, 0};

        EXPECT_EQ((lhs + rhs).d, (std::array<W3::uint64_t, 4>{0, 0, 1, 0}));
    }

    {
        // max + 1 overflows to zero at 256 bits.
        biguint256 lhs{};
        lhs.d.fill(std::numeric_limits<W3::uint64_t>::max());

        biguint256 rhs{};
        rhs.d[0] = 1;

        EXPECT_EQ((lhs + rhs).d, (std::array<W3::uint64_t, 4>{}));
    }

    {
        // Carry propagation also works when the rhs is an intrinsic integer.
        biguint256 lhs{};
        lhs.d = {std::numeric_limits<W3::uint64_t>::max(), 0, 0, 0};

        EXPECT_EQ((lhs + W3::uint64_t{1}).d,
                  (std::array<W3::uint64_t, 4>{0, 1, 0, 0}));
    }
}

TEST(Biguint256, Multiplication)
{
    {
        biguint256 lhs{};
        lhs.d[1] = 1;

        biguint256 rhs{};
        rhs.d[1] = 1;

        EXPECT_EQ((lhs * rhs).d, (std::array<W3::uint64_t, 4>{0, 0, 1, 0}));
    }

    {
        biguint256 lhs{};
        lhs.d.fill(std::numeric_limits<W3::uint64_t>::max());

        EXPECT_EQ((lhs * W3::uint64_t{2}).d, (std::array<W3::uint64_t, 4>{
            std::numeric_limits<W3::uint64_t>::max() - 1,
            std::numeric_limits<W3::uint64_t>::max(),
            std::numeric_limits<W3::uint64_t>::max(),
            std::numeric_limits<W3::uint64_t>::max()
        }));
    }
}
