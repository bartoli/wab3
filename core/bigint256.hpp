// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

// Basic types to operate on 256-bit integers

#include <w3stdint.h>
#include <array>
#include <cstddef>

// A 256-bit unsigned int implementation
struct biguint256
{
    // 4 64-bit parts forming 256 bits
    // First element is the lowest-value one; last is the highest.
    // bytes in uint64 elements use system's endianness.
    std::array<W3::uint64_t, 4> d;

    constexpr biguint256() noexcept : d{} {}
    constexpr biguint256(const biguint256& other) noexcept = default;
    constexpr biguint256(W3::uint64_t value) noexcept : d{value, 0, 0, 0} {}
    constexpr biguint256(W3::uint64_t high, W3::uint64_t upper_middle,
                         W3::uint64_t lower_middle, W3::uint64_t low) noexcept
        : d{low, lower_middle, upper_middle, high} {}

    [[nodiscard]] constexpr bool isZero() const noexcept;

    [[nodiscard]] constexpr bool operator<(const biguint256& other) const noexcept;
    [[nodiscard]] constexpr bool operator<=(const biguint256& other) const noexcept;
    [[nodiscard]] constexpr bool operator>(const biguint256& other) const noexcept;
    [[nodiscard]] constexpr bool operator>=(const biguint256& other) const noexcept;

    [[nodiscard]] constexpr biguint256 operator+(const biguint256& other) const noexcept;
    [[nodiscard]] constexpr biguint256 operator+(W3::uint64_t other) const noexcept;
    [[nodiscard]] constexpr biguint256 operator-(const biguint256& other) const noexcept;
    [[nodiscard]] constexpr biguint256 operator-(W3::uint64_t other) const noexcept;
    [[nodiscard]] constexpr biguint256 operator*(const biguint256& other) const noexcept;
    [[nodiscard]] constexpr biguint256 operator*(W3::uint64_t other) const noexcept;
};

constexpr biguint256 operator""_u256(const char* digits, std::size_t size);
constexpr biguint256 operator""_ux256(const char* digits, std::size_t size);


// Add two field values modulo the value MOD.  Both inputs are
// already in [0, MOD), so testing lhs against MOD - rhs tells us whether
// lhs + rhs would reach MOD.  This avoids overflowing a 256-bit addition
// before the reduction can be performed.
template<const biguint256& MOD>
[[nodiscard]] constexpr biguint256 addMod(const biguint256& lhs,
    const biguint256& rhs) noexcept;
template<const biguint256& MOD>
[[nodiscard]] constexpr biguint256 subMod(const biguint256& lhs, const biguint256& rhs) noexcept;

// Compute lhs * rhs modulo P with the binary "double and add" method.
    // For every bit of rhs, double the accumulated result, then add lhs when
    // that bit is set.  Reducing after every step keeps all intermediates
    // within one biguint256 instead of requiring a 512-bit product type.
template<const biguint256& MOD>
[[nodiscard]] constexpr biguint256 mulMod(const biguint256& lhs,
    const biguint256& rhs) noexcept;
//version for when one operand is a small constant, just compile consecutive addMod calls
template<const biguint256& MOD, unsigned int FACTOR>
[[nodiscard]] constexpr biguint256 mulMod(const biguint256& in) noexcept;

// Compute base^exponent modulo P using square-and-multiply.  Scanning
// exponent from its most-significant bit means the result is squared for
// each bit and multiplied by base only when that bit is one.
template<const biguint256& MOD>
[[nodiscard]] constexpr biguint256 powMod(const biguint256& base,
    const biguint256& exponent) noexcept;

//all the constexpr implementation details
#include "bigint256_constexpr.hpp"
