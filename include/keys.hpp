// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

/*
* Classes for manipulatiing secret/public keys, such that 
* PubKey = SecKey * G
*/

#include <bigint256.hpp>
#include <secp256k1.hpp>

#include <array>

//class for representing a secret
//length is 256-bit

class EcPoint;

class SecKey
{
public:
	static void generate(biguint256&);
	static SecKey generate();
	[[nodiscard]] constexpr static SecKey from(const biguint256& data);
	[[nodiscard]] static constexpr bool Invalid(const biguint256& data);
	[[nodiscard]] constexpr EcPoint getPubKey() const;
	[[nodiscard]] bool VerifyPubKey(const EcPoint&) const; //TODO
private:
	//forbid default constructon. Use generate() to avoid creating invalid seckeys
	SecKey() = delete;
	//internal construction only, after validating a 256 bit numeric value
	constexpr SecKey(const biguint256&);
	//copy is disabled until a need arises?
	SecKey(const SecKey&) = delete;
	SecKey(const SecKey&&) = delete;
	SecKey& operator=(const SecKey&) = delete;

	biguint256 _d;
};

//A (x,y) point on the secp256k1 elliptic curve
//Setting a point to be infinity means setting x and y to 0
//but any point with even x==0 is considered the infinity point
class CompressedPubKey;

class EcPoint
{
public:
	biguint256 x, y; //x,y coords of the point on the ec curve
	[[nodiscard]] constexpr bool isInf() const noexcept;
	[[nodiscard]] constexpr CompressedPubKey compress() const;
};

constexpr EcPoint G(W3::secp256k1::G_X, W3::secp256k1::G_Y);
constexpr EcPoint INF(0, 0);


/*
 * Takes advantage of the fact that a finite X coordinate has two possible Y coordinates:
 * Y and p - Y.
 * Store X plus the parity of Y to distinguish them.
 */
class CompressedPubKey
{
public:
	//x coord value.
	//we don't use uint256 here because alignment of 8 bytes would make the type 40 bytes,
	//and the main goal of storing compressed keys will be to store less bytes
	std::array<W3::uint8_t, 32> x{};

	//is the LSB of Y odd or even?
	//note : odd/even does not mean 'Y is positive or negative'.
	// It's really about oddness of that bit, and only that.
	// Y values will be either Y, or p-Y, and since p is odd,
	// we know that Y and p-Y can't be odd at the same time
	bool odd = false;

	//are we representing the infinity point?
	//x and odd fields have no meaning when infinity is true
	bool infinity = true;

	/*
	Return Y oddness.
	Should not be called on infinity, throws std::invalid_argument
	*/
	[[nodiscard]] constexpr bool isOdd() const;
	[[nodiscard]] constexpr bool isInf() const noexcept;	
	[[nodiscard]] constexpr EcPoint uncompress() const;
};

//all the constexpr implementation details
#include "keys_constexpr.hpp"
