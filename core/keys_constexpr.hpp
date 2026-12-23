// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

#include <stdexcept>

//TODO[perf] : add overload of the operators using those that can accept uint64_t to speed up arithmetics
constexpr biguint256 ONE{ 1 };
constexpr biguint256 TWO{ 2 };
constexpr biguint256 THREE{ 3 };
constexpr biguint256 FOUR{ 4 };
constexpr biguint256 EIGHT{ 8 };
constexpr biguint256 SEVEN{ 7 };

namespace detail
{
    struct JacobianPoint
    {
        biguint256 x;
        biguint256 y;
        biguint256 z;

        [[nodiscard]] constexpr bool isInf() const noexcept
        {
            return z.isZero();
        }
    };


    // Double a Jacobian point on y^2 = x^3 + 7.  The formula is specialized
    // for secp256k1's a = 0 and avoids a field inversion.
    [[nodiscard]] constexpr JacobianPoint doublePoint(const JacobianPoint& point) noexcept
    {
        using W3::secp256k1::CURVE_PRIME;

        if (point.isInf() || point.y.isZero())
            return {};

        const biguint256 y_squared = mulMod<CURVE_PRIME>(point.y, point.y);
        const biguint256 s = mulMod<CURVE_PRIME>(
            FOUR, mulMod<CURVE_PRIME>(point.x, y_squared));
        const biguint256 m = mulMod<CURVE_PRIME>(
            THREE, mulMod<CURVE_PRIME>(point.x, point.x));
        const biguint256 x = subMod<CURVE_PRIME>(mulMod<CURVE_PRIME>(m, m), addMod<CURVE_PRIME>(s, s));
        const biguint256 y = subMod<CURVE_PRIME>(
            mulMod<CURVE_PRIME>(m, subMod<CURVE_PRIME>(s, x)),
            mulMod<CURVE_PRIME>(EIGHT, mulMod<CURVE_PRIME>(y_squared, y_squared)));
        const biguint256 z = mulMod<CURVE_PRIME>(TWO, mulMod<CURVE_PRIME>(point.y, point.z));

        return { x, y, z };
    }

    // Add an affine point to a Jacobian point.  Keeping the generator affine
    // saves a field multiplication compared with a general Jacobian addition.
    [[nodiscard]] constexpr JacobianPoint addAffinePoint(const JacobianPoint& point,
        const EcPoint& affine) noexcept
    {
        using W3::secp256k1::CURVE_PRIME;
        if (point.isInf())
            return { affine.x, affine.y, ONE };

        const biguint256 z_squared = mulMod<CURVE_PRIME>(point.z, point.z);
        const biguint256 u = mulMod<CURVE_PRIME>(affine.x, z_squared);
        const biguint256 s = mulMod<CURVE_PRIME>(affine.y,
            mulMod<W3::secp256k1::CURVE_PRIME>(point.z, z_squared));
        const biguint256 h = subMod<CURVE_PRIME>(u, point.x);
        const biguint256 r = subMod<CURVE_PRIME>(s, point.y);

        if (h.isZero())
            return r.isZero() ? doublePoint(point) : JacobianPoint{};

        const biguint256 h_squared = mulMod<CURVE_PRIME>(h, h);
        const biguint256 h_cubed = mulMod<CURVE_PRIME>(h, h_squared);
        const biguint256 v = mulMod<CURVE_PRIME>(point.x, h_squared);
        const biguint256 x = subMod<CURVE_PRIME>(
            subMod<CURVE_PRIME>(mulMod<CURVE_PRIME>(r, r), h_cubed), addMod<CURVE_PRIME>(v, v));
        const biguint256 y = subMod<CURVE_PRIME>(
            mulMod<CURVE_PRIME>(r, subMod<CURVE_PRIME>(v, x)),
            mulMod<CURVE_PRIME>(point.y, h_cubed));
        const biguint256 z = mulMod<CURVE_PRIME>(point.z, h);

        return { x, y, z };
    }

    [[nodiscard]] constexpr EcPoint toAffine(const JacobianPoint& point) noexcept
    {
        using W3::secp256k1::CURVE_PRIME;

        if (point.isInf())
            return INF;

        const biguint256 exponent = CURVE_PRIME - TWO;
        const biguint256 z_inverse = powMod<CURVE_PRIME>(point.z, exponent);
        const biguint256 z_inverse_squared = mulMod<CURVE_PRIME>(z_inverse, z_inverse);

        return {
            mulMod<CURVE_PRIME>(point.x, z_inverse_squared),
            mulMod<CURVE_PRIME>(point.y, mulMod<CURVE_PRIME>(z_inverse, z_inverse_squared))
        };
    }
} //namespace detail


constexpr SecKey::SecKey(const biguint256& d)
    :_d(d)
{

}

constexpr SecKey SecKey::from(const biguint256& data)
{
    if (Invalid(data))
        throw std::invalid_argument("Secret key is outside the secp256k1 order range");

    return SecKey(data);
}

[[nodiscard]] constexpr bool SecKey::Invalid(const biguint256& data)
{
	return (data.isZero() || data >= W3::secp256k1::CURVE_ORDER);
}

[[nodiscard]] constexpr bool EcPoint::isInf() const noexcept
{
	return x.isZero();
}

[[nodiscard]] constexpr CompressedPubKey EcPoint::compress() const
{
    // Compression :
    // we keep the X value, and for Y, we only store if we
    // are in the positive of negative part of the curve

    CompressedPubKey compressed{};
    if (isInf())
        return compressed;

    compressed.infinity = false;
    compressed.odd = y.d[0] & 1U;
    for (std::size_t i = 0; i < 32; ++i)
    {
        compressed.x[i] = static_cast<W3::uint8_t>(
            x.d[(31 - i) / 8] >> ((7 - (i % 8)) * 8));
    }

    return compressed;
}

[[nodiscard]] constexpr bool CompressedPubKey::isOdd() const
{
    if (infinity)
        throw std::invalid_argument("isOdd() should not be called on infinity point");

	return odd;
}

[[nodiscard]] constexpr bool CompressedPubKey::isInf() const noexcept
{
	return infinity;
}

// Decode the 32-byte X coordinate. Coordinates are stored in big-endian byte
// order, while biguint256 stores limbs from least- to most-significant.
[[nodiscard]] constexpr biguint256 readBigEndian(const std::array<W3::uint8_t, 32>& bytes) noexcept
{
    biguint256 value{};

    for (std::size_t i = 0; i < 32; ++i)
    {
        value.d[(31 - i) / 8] |= static_cast<W3::uint64_t>(bytes[i])
            << ((7 - (i % 8)) * 8);
    }

    return value;
}


constexpr EcPoint CompressedPubKey::uncompress() const
{
    //uncompress : based on x and parity, recompute Y
    //based on curve formula
    if (isInf())
    {
        return INF;
    }

    const biguint256 x = readBigEndian(this->x);
    if (x >= W3::secp256k1::CURVE_PRIME)
        throw std::invalid_argument("Compressed SEC1 point x-coordinate is out of range");

    // secp256k1 uses y^2 = x^3 + 7 (mod P).  The compressed form supplies x,
    // so first calculate the right-hand side whose square root is y.
    const biguint256 rhs = addMod<W3::secp256k1::CURVE_PRIME>(
        mulMod<W3::secp256k1::CURVE_PRIME>(mulMod<W3::secp256k1::CURVE_PRIME>(x, x), x), SEVEN);

    // P is 3 modulo 4, so a square root modulo P is rhs^((P + 1) / 4).
    // biguint256 has no right-shift operator yet; copy every bit of P + 1
    // down by two positions to divide it by four.
    const biguint256 square_root_exponent = W3::secp256k1::CURVE_PRIME + ONE;
    biguint256 exponent{};
    for (std::size_t bit = 2; bit < 256; ++bit)
    {
        if ((square_root_exponent.d[bit / 64] >> bit % 64) & 1U)
            exponent.d[(bit - 2) / 64] |= W3::uint64_t{ 1 } << ((bit - 2) % 64);
    }

    // A non-residue has no square root.  Squaring the candidate verifies
    // that this is a real curve point rather than malformed input.
    biguint256 y = powMod<W3::secp256k1::CURVE_PRIME>(rhs, exponent);
    if (mulMod<W3::secp256k1::CURVE_PRIME>(y, y).d != rhs.d)
        throw std::invalid_argument("Compressed SEC1 point is not on secp256k1");

    // The two roots are y and P - y. Select the one whose parity matches the
    // stored compressed-point parity bit.
    if ((y.d[0] & 1U) != isOdd())
        y = W3::secp256k1::CURVE_PRIME - y;

    return EcPoint{ x, y };
}


constexpr EcPoint SecKey::getPubKey() const
{
    // TODO : use Montgomery ladder for the multiplication,
    // so the operation is constant time and the operation
    // time does not leak info about the private key?

    detail::JacobianPoint result{};

    for (std::size_t bit = 256; bit-- > 0;)
    {
        result = doublePoint(result);
        if ((_d.d[bit / 64] >> (bit % 64)) & 1U)
            result = addAffinePoint(result, G);
    }

    return toAffine(result);
}
