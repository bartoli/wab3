// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <core/keys.hpp>

#include <gtest/gtest.h>

constexpr int KEY_GENERATION_COUNT = 100;
constexpr biguint256 ZERO{};

TEST(SecKey, GenerateProducesValueInCurveOrderRange)
{
    for (int i = 0; i < KEY_GENERATION_COUNT; ++i)
    {
        biguint256 secret_key{};
        SecKey::generate(secret_key);

        EXPECT_TRUE(secret_key > ZERO);
        EXPECT_TRUE(secret_key < W3::secp256k1::CURVE_ORDER);
    }
}
