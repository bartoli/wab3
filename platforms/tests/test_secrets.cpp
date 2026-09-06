// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <platforms/interface/secrets_i.hpp>

#include <array>

#include <gtest/gtest.h>

#if defined(__EMSCRIPTEN__)
#include <platforms/wasm/secrets_wasm.hpp>
WasmSecretGenerator instance;

#elif defined(WIN32)
#include <platforms/windows/secrets_win.hpp>
W32SecretGenerator instance;

#elif defined(__linux__)
#include <platforms/linux/secrets_lin.hpp>
LinSecretGenerator instance;

#elif defined(__ANDROID__)
#error "Android secret generation is not implemented"
#else
#error "Unsupported platform"
#endif
ISecretGenerator* inst(&instance);

TEST(PlatformTests, genSecret256) {
    //test it actually runs something
    std::array<W3::uint8_t, 32> in_buf{};
    std::array<W3::uint8_t, 32> out_buf = in_buf;
    inst->genSecret256(std::span<W3::uint8_t, 32>{out_buf});
    EXPECT_NE(in_buf, out_buf);
    //also test the other overload
    out_buf = in_buf;
    EXPECT_EQ(in_buf, out_buf);
    inst->genSecret256(std::span<W3::uint8_t>{out_buf});
    EXPECT_NE(in_buf, out_buf);

    //test successive calls don't return the same thing
    std::array<W3::uint8_t, 32> out_buf2 = in_buf;
    inst->genSecret256(std::span<W3::uint8_t, 32>{out_buf2});
    EXPECT_NE(out_buf, out_buf2);

    //secret should not depend on such trivial things as time(). calls in the same second should return different results
    //TODO 

    //test invalid buffer sizes (not needed as span size is specified)
    std::vector<W3::uint8_t> empty_buf;
    EXPECT_THROW(inst->genSecret256(std::span<W3::uint8_t>(empty_buf)), std::length_error);

    //test data is not written before or after
    std::array<W3::uint8_t, 34> buf34{};
    inst->genSecret256(std::span<W3::uint8_t, 32>{buf34.begin()+1, 32});
    EXPECT_EQ(buf34[0], 0);
    EXPECT_EQ(buf34[33], 0);

    //test the overload in the base method is still accessible through ref to derived class
    std::array<W3::uint8_t, 32> out_buf3 = in_buf;
    instance.genSecret256(std::span<W3::uint8_t>{out_buf3});
    EXPECT_NE(in_buf, out_buf3);

    //generating N secrets, check that there is not a single byte that stays constant
    //TODO
}
