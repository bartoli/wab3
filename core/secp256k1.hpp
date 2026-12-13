// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

//secp256k1 primitives required by the project

#include <bigint256.hpp>

namespace W3
{
    namespace secp256k1
    {
        constexpr biguint256 G_X = "0x79BE667EF9DCBBAC55A06295CE870B07029BFCDB2DCE28D959F2815B16F81798"_ux256;
        constexpr biguint256 G_Y = "0x483ADA7726A3C4655DA4FBFC0E1108A8FD17B448A68554199C47D08FFB10D4B8"_ux256;
        constexpr biguint256 CURVE_PRIME = "0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEFFFFFC2F"_ux256;
        constexpr biguint256 CURVE_ORDER = "0xFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFEBAAEDCE6AF48A03BBFD25E8CD0364141"_ux256;
    }
}

