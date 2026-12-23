// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <core/keys.hpp>
#include <secrets.hpp>
#include <span>
#include <stdexcept>

using W3::secp256k1::CURVE_PRIME;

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


