// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <core/secrets.hpp>

#include <array>
#include <vector> 

#include <gtest/gtest.h>


TEST(Secrets, genSecret256)
{
    constexpr std::array<W3::uint8_t, 32> ZEROES{}; //all zeroes data
    
    std::array<W3::uint8_t, 32> out_buf = ZEROES;

    //test it actually fills the buffer
    //check the version with valid length at compile time
    W3::secrets::genSecret256(std::span<W3::uint8_t>{out_buf});
    EXPECT_NE(ZEROES, out_buf);
    //check the version with length checked at runtime
    out_buf = ZEROES;
    W3::secrets::genSecret256(std::span<W3::uint8_t, 32>{out_buf});
    EXPECT_NE(ZEROES, out_buf);
    
    //test invalid buffer sizes
    std::vector<W3::uint8_t> empty_buf; // Empty
    EXPECT_THROW(W3::secrets::genSecret256(std::span<W3::uint8_t>(empty_buf)), std::length_error);
    std::array<W3::uint8_t, 31> buf31{}; // too small
    EXPECT_THROW(W3::secrets::genSecret256(std::span<W3::uint8_t>{buf31}), std::length_error);
    std::array<W3::uint8_t, 33> buf33{}; // too long
    EXPECT_THROW(W3::secrets::genSecret256(std::span<W3::uint8_t>{buf33}), std::length_error);

    //test successive calls don't return the same thing
    std::array<W3::uint8_t, 32> out_buf2 = ZEROES;
    W3::secrets::genSecret256(std::span<W3::uint8_t, 32>{out_buf2});
    EXPECT_NE(out_buf, out_buf2);

    //test data is not written before or after
    std::array<W3::uint8_t, 34> buf34{};
    W3::secrets::genSecret256(std::span<W3::uint8_t, 32>{buf34.begin()+1, 32});
    EXPECT_EQ(buf34[0], 0);
    EXPECT_EQ(buf34[33], 0);

    //secret should not depend on such trivial things as time(). calls in the same second should return different results
    //TODO 

    //generating N secrets, check that there is not a single byte that stays constant
    //TODO
}
