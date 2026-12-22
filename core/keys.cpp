// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <core/keys.hpp>
#include <secrets.hpp>
#include <span>
#include <stdexcept>

using W3::secp256k1::CURVE_PRIME;

namespace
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
    [[nodiscard]] JacobianPoint doublePoint(const JacobianPoint& point) noexcept
    {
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

        return {x, y, z};
    }

    // Add an affine point to a Jacobian point.  Keeping the generator affine
    // saves a field multiplication compared with a general Jacobian addition.
    [[nodiscard]] JacobianPoint addAffinePoint(const JacobianPoint& point,
                                                const EcPoint& affine) noexcept
    {
        if (point.isInf())
            return {affine.x, affine.y, ONE};

        const biguint256 z_squared = mulMod<CURVE_PRIME>(point.z, point.z);
        const biguint256 u = mulMod<CURVE_PRIME>(affine.x, z_squared);
        const biguint256 s = mulMod<CURVE_PRIME>(affine.y,
            mulMod<CURVE_PRIME>(point.z, z_squared));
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

        return {x, y, z};
    }

    [[nodiscard]] EcPoint toAffine(const JacobianPoint& point) noexcept
    {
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

} // namespace

void SecKey::generate(biguint256& d)
{
	do
	{
		W3::secrets::genSecret256(
			std::span<W3::uint8_t, 32>(reinterpret_cast<W3::uint8_t*>(d.d.data()), 32));
	} while (SecKey::Invalid(d));
}

SecKey SecKey::generate()
{
	biguint256 d;
	generate(d);
	return SecKey(d);
}

EcPoint SecKey::getPubKey() const
{
    // TODO : use Montgomery ladder for the multiplication,
    // so the operation si constant time and the operation
    // time does not leak info about the private key?

    JacobianPoint result{};

    for (std::size_t bit = 256; bit-- > 0;)
    {
        result = doublePoint(result);
        if ((_d.d[bit / 64] >> (bit % 64)) & 1U)
            result = addAffinePoint(result, G);
    }

    return toAffine(result);
}

CompressedPubKey EcPoint::compress() const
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

