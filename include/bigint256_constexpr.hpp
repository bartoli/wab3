// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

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
 Subtraction of another value.  Like native unsigned integers, this wraps
 modulo 2^256 when the rhs is greater than the lhs.
*/
constexpr biguint256 biguint256::operator-(const biguint256& other) const noexcept
{
    biguint256 result{};
    W3::uint64_t borrow = 0;

    for (std::size_t i = 0; i < d.size(); ++i)
    {
        const W3::uint64_t subtrahend = other.d[i] + borrow;
        const bool subtrahend_overflowed = subtrahend < other.d[i];
        result.d[i] = d[i] - subtrahend;
        borrow = subtrahend_overflowed || d[i] < subtrahend;
    }

    return result;
}

constexpr biguint256 biguint256::operator-(W3::uint64_t other) const noexcept
{
    biguint256 result = *this;

    const W3::uint64_t low = result.d[0];
    result.d[0] = low - other;
    if (low >= other)
        return result;

    for (std::size_t i = 1; i < result.d.size(); ++i)
    {
        const W3::uint64_t limb = result.d[i];
        result.d[i] = limb - 1;

        if (limb != 0)
            break;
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
    return *this * biguint256{ other };
}

constexpr biguint256 operator""_u256(const char* digits, std::size_t size)
{
    biguint256 result{};

    for (std::size_t i = 0; i < size; ++i)
    {
        if (digits[i] < '0' || digits[i] > '9')
            throw "biguint256 literals must contain decimal digits only";

        uint64_t carry = static_cast<uint64_t>(digits[i] - '0');

        for (std::size_t limb = 0; limb < result.d.size(); ++limb)
        {
            const uint64_t low = result.d[limb] & 0xFFFFFFFFULL;
            const uint64_t low_product = low * 10 + carry;
            const uint64_t high = result.d[limb] >> 32;
            const uint64_t high_product = high * 10 + (low_product >> 32);

            result.d[limb] = (low_product & 0xFFFFFFFFULL) | (high_product << 32);
            carry = high_product >> 32;
        }

        if (carry != 0)
            throw "biguint256 decimal literal is out of range";
    }

    return result;
}


constexpr biguint256 operator""_ux256(const char* digits, std::size_t size)
{
    if (size < 3 || digits[0] != '0' || (digits[1] != 'x' && digits[1] != 'X'))
        throw "biguint256 hexadecimal literals must begin with 0x";

    if (size - 2 > 64)
        throw "biguint256 hexadecimal literal is out of range";

    biguint256 result{};

    for (std::size_t offset = 0; offset < size - 2; ++offset)
    {
        uint64_t value{};
        const char digit = digits[size - 1 - offset];

        if (digit >= '0' && digit <= '9')
            value = static_cast<uint64_t>(digit - '0');
        else if (digit >= 'a' && digit <= 'f')
            value = static_cast<uint64_t>(digit - 'a' + 10);
        else if (digit >= 'A' && digit <= 'F')
            value = static_cast<uint64_t>(digit - 'A' + 10);
        else
            throw "biguint256 hexadecimal literals must contain hexadecimal digits only";

        result.d[offset / 16] |= value << ((offset % 16) * 4);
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

// Add two field values modulo the value MOD.  Both inputs are
// already in [0, MOD), so testing lhs against MOD - rhs tells us whether
// lhs + rhs would reach MOD.  This avoids overflowing a 256-bit addition
// before the reduction can be performed.
template<const biguint256& MOD>
[[nodiscard]] constexpr biguint256 addMod(const biguint256& lhs,
    const biguint256& rhs) noexcept
{
    const biguint256 mod_minus_rhs = MOD - rhs;
    if (lhs >= mod_minus_rhs)
        return lhs - mod_minus_rhs;

    return lhs + rhs;
}

template<const biguint256& MOD>
[[nodiscard]] constexpr biguint256 subMod(const biguint256& lhs, const biguint256& rhs) noexcept
{
    if (lhs >= rhs)
        return lhs - rhs;

    return MOD - (rhs - lhs);
}

// Compute lhs * rhs modulo P with the binary "double and add" method.
    // For every bit of rhs, double the accumulated result, then add lhs when
    // that bit is set.  Reducing after every step keeps all intermediates
    // within one biguint256 instead of requiring a 512-bit product type.
template<const biguint256& MOD>
[[nodiscard]] constexpr biguint256 mulMod(const biguint256& lhs,
    const biguint256& rhs) noexcept
{
    biguint256 result{};

    std::size_t limb = rhs.d.size();
    while (limb > 0 && rhs.d[limb - 1] == 0)
        --limb;

    if (limb == 0)
        return result;

    uint64_t bits = rhs.d[limb - 1];
    std::size_t bit = 64;
    while ((bits >> (bit - 1)) == 0)
        --bit;

    for (std::size_t current_limb = limb; current_limb-- > 0;)
    {
        const std::size_t bit_count = current_limb == limb - 1 ? bit : 64;
        for (std::size_t current_bit = bit_count; current_bit-- > 0;)
        {
            result = addMod<MOD>(result, result);
            if ((rhs.d[current_limb] >> current_bit) & 1U)
                result = addMod<MOD>(result, lhs);
        }
    }

    return result;
}

template<const biguint256& MOD, unsigned int FACTOR>
[[nodiscard]] constexpr biguint256 mulMod(const biguint256& in) noexcept
{
    biguint256 result{};
    biguint256 addend = in;
    unsigned int factor = FACTOR;

    while (factor != 0)
    {
        if (factor & 1U)
            result = addMod<MOD>(result, addend);

        factor >>= 1;
        if (factor != 0)
            addend = addMod<MOD>(addend, addend);
    }

    return result;
}

// Compute base^exponent modulo P using square-and-multiply.  Scanning
// exponent from its most-significant bit means the result is squared for
// each bit and multiplied by base only when that bit is one.
template<const biguint256& MOD>
[[nodiscard]] constexpr biguint256 powMod(const biguint256& base,
    const biguint256& exponent) noexcept
{
    biguint256 result{ 1 };

    for (std::size_t bit = 256; bit-- > 0;)
    {
        result = mulMod<MOD>(result, result);
        if ((exponent.d[bit / 64] >> (bit % 64)) & 1U)
            result = mulMod<MOD>(result, base);
    }

    return result;
}
