// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

/*
* Classes for manipulatiing secret/public keys, such that 
* PubKey = SecKey * G
*/

#include <bigint256.hpp>
#include <secp256k1.hpp>

//class for representing a secret
//length is 256-bit
//copy is disabled until a need arises?

class SecKey
{
public:
	static void generate(biguint256&);
	static SecKey generate();
	static constexpr bool Invalid(const biguint256& data);
private:
	SecKey() = delete; //forbid default constructon. Use generate() to avoid creating invalid seckeys
	SecKey(const biguint256&);
	biguint256 _d;
};

constexpr bool SecKey::Invalid(const biguint256& data)
{
	return (data.isZero() || data >= W3::secp256k1::CURVE_ORDER);
}