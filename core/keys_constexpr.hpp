#pragma once

#include <stdexcept>

//TODO[perf] : add overload of the operators using those that can accept uint64_t to speed up arithmetics
constexpr biguint256 ONE{ 1 };
constexpr biguint256 TWO{ 2 };
constexpr biguint256 THREE{ 3 };
constexpr biguint256 FOUR{ 4 };
constexpr biguint256 EIGHT{ 8 };
constexpr biguint256 SEVEN{ 7 };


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

constexpr bool SecKey::Invalid(const biguint256& data)
{
	return (data.isZero() || data >= W3::secp256k1::CURVE_ORDER);
}

[[nodiscard]] constexpr bool EcPoint::isInf() const noexcept
{
	return x.isZero();
}

[[nodiscard]] constexpr bool CompressedPubKey::isCompressed() const noexcept
{
	return d[0] == 0x02 || d[0] == 0x03;
}

[[nodiscard]] constexpr bool CompressedPubKey::isOdd() const noexcept {
	return d[0] & 1;
}
[[nodiscard]] constexpr bool CompressedPubKey::isInf() const noexcept
{
	return d[0] == 0;
}


// Decode the 32-byte X coordinate after the SEC1 prefix.  SEC1 stores
// coordinates in big-endian byte order, while biguint256 stores limbs
// from least- to most-significant.
[[nodiscard]] constexpr biguint256 readBigEndian(const std::array<W3::uint8_t, 33>& bytes) noexcept
{
    biguint256 value{};

    for (std::size_t i = 0; i < 32; ++i)
    {
        value.d[(31 - i) / 8] |= static_cast<W3::uint64_t>(bytes[i + 1])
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

    if (d[0] != 0x02 && d[0] != 0x03)
        throw std::invalid_argument("Invalid compressed SEC1 point prefix");

    const biguint256 x = readBigEndian(d);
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

    // The two roots are y and P - y.  Select the one whose parity matches
    // the 0x02 (even) or 0x03 (odd) SEC1 prefix.
    if ((y.d[0] & 1U) != isOdd())
        y = W3::secp256k1::CURVE_PRIME - y;

    return EcPoint{ x, y };
}
