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
    std::array<uint8_t, 32> in_buf{};
    std::array<uint8_t, 32> out_buf = in_buf;
    inst->genSecret256(std::span<uint8_t, 32>{out_buf});
    EXPECT_NE(in_buf, out_buf);
    //also test the other overload
    out_buf = in_buf;
    EXPECT_EQ(in_buf, out_buf);
    inst->genSecret256(std::span<uint8_t>{out_buf});
    EXPECT_NE(in_buf, out_buf);

    //test successive calls don't return the same thing
    std::array<uint8_t, 32> out_buf2 = in_buf;
    inst->genSecret256(std::span<uint8_t, 32>{out_buf2});
    EXPECT_NE(out_buf, out_buf2);

    //test invalid buffer sizes (not needed as span size is specified)
    std::vector<uint8_t> empty_buf;
    EXPECT_THROW(inst->genSecret256(std::span<uint8_t>(empty_buf)), std::length_error);

    //test data is not written before or after
    std::array<uint8_t, 34> buf34{};
    inst->genSecret256(std::span<uint8_t, 32>{buf34.begin()+1, 32});
    EXPECT_EQ(buf34[0], 0);
    EXPECT_EQ(buf34[33], 0);

    //test the overload in the base method is still accessible through ref to derived class
    std::array<uint8_t, 32> out_buf3 = in_buf;
    instance.genSecret256(std::span<uint8_t>{out_buf3});
    EXPECT_NE(in_buf, out_buf3);
}
