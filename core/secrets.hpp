// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

#include <w3stdint.h>

#include <span>
#include <stdexcept>

namespace W3
{
	namespace secrets
	{
        //Generate a 256-bit cryptographically secure random secret
        void genSecret256(std::span<W3::uint8_t, 32> bytes);
        inline void genSecret256(std::span<W3::uint8_t> bytes)
        {
            if (bytes.size() != 32)
                throw std::length_error("Expected 32 bytes, but buffer has a different size");

            genSecret256(std::span<W3::uint8_t, 32>{bytes.data(), 32});
        }		
	} //namespace secrets
} //namespace W3