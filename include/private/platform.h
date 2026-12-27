// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

//In-project macros for detecting target build platform in an homogeneous way
//TODO : move this in a private headers subfolder

// This is a PRIVATE header.
// It should not be included in a public header
// It is not guaranteed to keep backwards compatible content between releases

#if defined(__EMSCRIPTEN__)
#define W3_PLAT_WASM

#elif defined(_WIN32)
#define W3_PLAT_WIN

//placed before linux, because android also defines __linux__
#elif defined(__ANDROID__)
#define W3_PLAT_NDK
#error "Wab3 Not implemented yet for NDK"

#elif defined(__linux__)
#define W3_PLAT_LIN

#else
#error "Unsupported platform"
#endif

