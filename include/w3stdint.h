// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Wab3 Contributors

#pragma once

#include <cstdint>

/*
int definitions similar to stdint.h / cstdint
We want to have some field size types, but also with same C type as much as possible to avoid some issues, 
like int64_t not mapping to the same type depending on compiler (long / long long),
resulting in some template overload issues, swig typemap issues,....

Standard stdint types are allowed in the codebase, but not in public APIs

*/

namespace W3 {
    using uint8_t = unsigned char;
    using int64_t = long long;
    using uint64_t = unsigned long long;
}