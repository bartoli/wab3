// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <secrets.hpp>
#include <private/platform.h>

#ifdef W3_PLAT_WIN
#include <stdexcept>
#include <Windows.h>
#include <bcrypt.h> // Bcrypt.lib
#elif defined(W3_PLAT_LIN) || defined(W3_PLAT_WASM)
#include <stddef.h> // wasm header for getentropy uses size_t without delcaring it
#include <sys/random.h>
#endif
namespace W3
{
    namespace secrets
    {
        void genSecret256(std::span<W3::uint8_t, 32> bytes)
        {
            /*
            * getrandom / getentropy choice :
            * Both are present in linux/emscripten headers, but only getentropy has a WASI implem
            * On Linux native, we still choose getrandom, because getentropy is calling getrandom,
            * so it should be more efficient to tailor it to our need
            * If this ever runs before kernel has initialized the rng, then getentropy might be
            * better to ensure 1 call returns 32 bytes of entropy
            *
            * <random> also is not cryptographically secure
            */

#ifdef W3_PLAT_WIN
            auto status = BCryptGenRandom(nullptr, bytes.data(), 32, BCRYPT_USE_SYSTEM_PREFERRED_RNG);
            if (!BCRYPT_SUCCESS(status))
                throw std::invalid_argument("Invalid BCrypt arguments");

#elif defined(W3_PLAT_LIN)
            ssize_t ret;
            //notes:
            //- We know getrandom() could not return the full 32 bytes if the kernle has not inityialized the rng yet,
            //  but wab3 will not be used in that case (for now?)
            //- keep a retry loop in case a signal has interrupted it
            do {
                ret = getrandom(bytes.data(), 32, 0);
            } while (ret == -1 && errno == EINTR);
            if (ret != 32)
                throw std::runtime_error("Could not genez brate secure random bytes");

#elif defined(W3_PLAT_WASM)
            if (getentropy(bytes.data(), bytes.size()) != 0)
                throw std::runtime_error("Could not generate secure random bytes");
#elif defined(W3_PLAT_NDK)
#endif
        }

    }
}

