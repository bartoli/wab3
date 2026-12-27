// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

/*
* Public constexpr implementation for sha256
*/
#include <w3stdint.h>

#include <array>
#include <bit>
#include <algorithm>
#include <span>

namespace detail
{
    // Initial value derived from the fractional parts of(
    // the square roots of the first eight prime numbers.
    constexpr std::array<uint32_t, 8> INITIAL_H{
        0x6a09e667, 0xbb67ae85,
        0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c,
        0x1f83d9ab, 0x5be0cd19
    };

    constexpr uint32_t Ch(uint32_t x, uint32_t y, uint32_t z)
    {
        return (x & y) ^ (~x & z);
    }

    constexpr uint32_t Maj(uint32_t x, uint32_t y, uint32_t z)
    {
        return (x & y) ^ (x & z) ^ (y & z);
    }

    constexpr uint32_t Sigma0(uint32_t x)
    {
        return std::rotr(x, 2)
            ^ std::rotr(x, 13)
            ^ std::rotr(x, 22);
    }

    constexpr uint32_t Sigma1(uint32_t x)
    {
        return std::rotr(x, 6)
            ^ std::rotr(x, 11)
            ^ std::rotr(x, 25);
    }

    constexpr uint32_t sigma0(uint32_t x)
    {
        return std::rotr(x, 7)
            ^ std::rotr(x, 18)
            ^ (x >> 3);
    }

    constexpr uint32_t sigma1(uint32_t x)
    {
        return std::rotr(x, 17)
            ^ std::rotr(x, 19)
            ^ (x >> 10);
    }

    constexpr uint32_t K[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5,
        0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
        0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
        0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
        0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc,
        0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
        0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
        0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
        0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
        0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
        0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3,
        0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
        0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5,
        0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
        0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
    };

    constexpr void Compress(
        std::span<uint32_t, 8> H,
        std::span<const uint8_t, 64> block)
    {
        //Expand each block into a message schedule
        uint32_t W[64];
        for (size_t i = 0; i < 16; ++i)
        {
            W[i] = (uint32_t(block[4 * i]) << 24)
                | (uint32_t(block[4 * i + 1]) << 16)
                | (uint32_t(block[4 * i + 2]) << 8)
                | uint32_t(block[4 * i + 3]);
        }
        for (size_t i = 16; i < 64; ++i)
        {
            W[i] = sigma1(W[i - 2])
                + W[i - 7]
                + sigma0(W[i - 15])
                + W[i - 16];
        }

        //perform the 64 compression rounds
        uint32_t a = H[0];
        uint32_t b = H[1];
        uint32_t c = H[2];
        uint32_t d = H[3];
        uint32_t e = H[4];
        uint32_t f = H[5];
        uint32_t g = H[6];
        uint32_t h = H[7];
        for (size_t i = 0; i < 64; ++i)
        {
            uint32_t T1 = h + Sigma1(e) + Ch(e, f, g)
                + K[i] + W[i];
            uint32_t T2 = Sigma0(a) + Maj(a, b, c);
            h = g;
            g = f;
            f = e;
            e = d + T1;
            d = c;
            c = b;
            b = a;
            a = T1 + T2;
        }

        //update the hash state
        H[0] += a;
        H[1] += b;
        H[2] += c;
        H[3] += d;
        H[4] += e;
        H[5] += f;
        H[6] += g;
        H[7] += h;
    }

    constexpr void ProcessBlocks(
        std::span<uint32_t, 8> H,
        std::span<const uint8_t> data)
    {
        const uint64_t bit_length = uint64_t(data.size()) * 8;

        // Process all complete blocks without copying.
        while (data.size() >= 64)
        {
            Compress(H, data.first<64>());
            data = data.subspan(64);
        }

        // Build the final padded block.
        std::array<uint8_t, 64> block{};

        std::copy(data.begin(), data.end(), block.begin());

        // Append the mandatory padding marker.
        block[data.size()] = 0x80;

        // If there is not enough room for the length,
        // compress this block and start a new one.
        if (data.size() >= 56)
        {
            Compress(H, block);
            block.fill(0);
        }

        // Encode the original bit length in big-endian.
        for (size_t i = 0; i < 8; ++i)
        {
            block[63 - i] = uint8_t(bit_length >> (8 * i));
        }

        Compress(H, block);
    }
} //namespace detail

constexpr void Sha256(
    std::span<uint8_t, 32> result,
    std::span<const uint8_t> data)
{
    std::array<uint32_t, 8> H = detail::INITIAL_H;
    detail::ProcessBlocks(H, data);

    //assemble result
    for (size_t i = 0; i < 8; ++i)
    {
        result[4 * i] = uint8_t(H[i] >> 24);
        result[4 * i + 1] = uint8_t(H[i] >> 16);
        result[4 * i + 2] = uint8_t(H[i] >> 8);
        result[4 * i + 3] = uint8_t(H[i]);
    }
}
