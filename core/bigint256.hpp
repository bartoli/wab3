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
    [[nodiscard]] constexpr biguint256 operator*(const biguint256& other) const noexcept;
    [[nodiscard]] constexpr biguint256 operator*(W3::uint64_t other) const noexcept;
};

//todo : move what's next in implementation headers,
// but only when when we will add platform specific optimized implementations

constexpr bool biguint256::operator<(const biguint256& other) const noexcept
{
    for (std::size_t i = d.size(); i-- > 0;)
    {
        if (d[i] != other.d[i])
            return d[i] < other.d[i];
    }

    return false;
}

constexpr bool biguint256::operator<=(const biguint256& other) const noexcept
{
    return !(*this > other);
}

constexpr bool biguint256::operator>(const biguint256& other) const noexcept
{
    return other < *this;
}

constexpr bool biguint256::operator>=(const biguint256& other) const noexcept
{
    return !(*this < other);
}

/*
 Addition of another value
*/
constexpr biguint256 biguint256::operator+(const biguint256& other) const noexcept
{
    biguint256 result{};
    uint64_t carry = 0;

    for (std::size_t i = 0; i < d.size(); ++i)
    {
        //add and keep lower 64-bit of the result
        const uint64_t partial = d[i] + other.d[i];
        //add 1 as carry if previous step had one
        const uint64_t sum = partial + carry;

        result.d[i] = sum;
        // Carry occurs if the result is smaller than one of the two operands.
        carry = (partial < d[i]) || (sum < partial);
    }

    return result;
}

/*
Slightly faster addition for when rhs is smaller
*/
constexpr biguint256 biguint256::operator+(W3::uint64_t other) const noexcept
{
    biguint256 result = *this;

    for (std::size_t i = 0; i < d.size(); ++i)
    {
        const uint64_t sum = result.d[i] + other;
        result.d[i] = sum;

        if (sum >= other)
            break;

        other = 1;
    }

    return result;
}

/*
 Multiplication of another value
*/
constexpr biguint256 biguint256::operator*(const biguint256& other) const noexcept
{
    biguint256 result{};

    for (std::size_t i = 0; i < d.size(); ++i)
    {
        uint64_t carry = 0;
        const uint64_t lhs_low = d[i] & 0xFFFFFFFFULL;
        const uint64_t lhs_high = d[i] >> 32;

        for (std::size_t j = 0; j + i < d.size(); ++j)
        {
            const uint64_t rhs_low = other.d[j] & 0xFFFFFFFFULL;
            const uint64_t rhs_high = other.d[j] >> 32;

            const uint64_t low_product = lhs_low * rhs_low;
            const uint64_t cross_product_1 = lhs_low * rhs_high;
            const uint64_t cross_product_2 = lhs_high * rhs_low;
            const uint64_t high_product = lhs_high * rhs_high;

            uint64_t product_low = low_product;
            const uint64_t cross_low_1 = cross_product_1 << 32;
            product_low += cross_low_1;
            uint64_t product_high = high_product + (cross_product_1 >> 32)
                + (product_low < cross_low_1);

            const uint64_t cross_low_2 = cross_product_2 << 32;
            product_low += cross_low_2;
            product_high += (cross_product_2 >> 32) + (product_low < cross_low_2);

            const uint64_t partial = product_low + result.d[i + j];
            const uint64_t sum = partial + carry;
            result.d[i + j] = sum;

            carry = product_high + (partial < product_low) + (sum < partial);
        }
    }

    return result;
}

/*
 Slightly faster multiplication for when rhs is smaller
*/
constexpr biguint256 biguint256::operator*(W3::uint64_t other) const noexcept
{
    return *this * biguint256{other};
}

constexpr biguint256 operator""_u256(const char* digits, std::size_t size)
{
    biguint256 result{};

    for (std::size_t i = 0; i < size; ++i)
    {
        if (digits[i] < '0' || digits[i] > '9')
            throw "biguint256 literals must contain decimal digits only";

        result = result * uint64_t{10}
            + static_cast<uint64_t>(digits[i] - '0');
    }

    return result;
}


constexpr biguint256 operator""_ux256(const char* digits, std::size_t size)
{
    if (size < 3 || digits[0] != '0' || (digits[1] != 'x' && digits[1] != 'X'))
        throw "biguint256 hexadecimal literals must begin with 0x";

    biguint256 result{};

    for (std::size_t i = 2; i < size; ++i)
    {
        uint64_t value{};

        if (digits[i] >= '0' && digits[i] <= '9')
            value = static_cast<uint64_t>(digits[i] - '0');
        else if (digits[i] >= 'a' && digits[i] <= 'f')
            value = static_cast<uint64_t>(digits[i] - 'a' + 10);
        else if (digits[i] >= 'A' && digits[i] <= 'F')
            value = static_cast<uint64_t>(digits[i] - 'A' + 10);
        else
            throw "biguint256 hexadecimal literals must contain hexadecimal digits only";

        result = result * uint64_t{16} + value;
    }

    return result;
}

/*
* Tells if the data contains all zeroes
*/
constexpr bool biguint256::isZero() const noexcept
{
    return (d[0] | d[1] | d[2] | d[3]) == 0;
}
