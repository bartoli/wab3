// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#include <platforms/wasm/secrets_wasm.hpp>

#include <emscripten/emscripten.h>

EM_JS(void, wasm_get_secure_random, (std::uint8_t* bytes, std::size_t size), {
    const output = HEAPU8.subarray(bytes, bytes + size);

    if (typeof crypto !== 'undefined' && typeof crypto.getRandomValues === 'function') {
        crypto.getRandomValues(output);
        return;
    }

    if (typeof require === 'function') {
        require('crypto').randomFillSync(output);
        return;
    }

    throw new Error('No secure random source is available');
});

WasmSecretGenerator::~WasmSecretGenerator() = default;

void WasmSecretGenerator::genSecret256(std::span<uint8_t, 32> bytes)
{
    //use JS's crypto methods
    wasm_get_secure_random(bytes.data(), bytes.size());
}
