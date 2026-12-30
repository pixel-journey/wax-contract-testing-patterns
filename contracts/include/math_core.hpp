#pragma once

#include <cstdint>
#include <vector>

namespace px_math {

static constexpr uint64_t BPS_DENOM = 10000ULL;

// Pure C++17 contract math — zero CDT headers required!
// Compiles identically under waxteam/cdt-cpp (WASM) and host g++/clang++ (native unit tests).

inline bool safe_add_u64(uint64_t a, uint64_t b, uint64_t max_val, uint64_t& out) {
    if (a > max_val || b > max_val - a) return false;
    out = a + b;
    return true;
}

inline uint64_t fee_bps_floor(uint64_t amount, uint64_t bps) {
    const __uint128_t num = static_cast<__uint128_t>(amount) * bps;
    return static_cast<uint64_t>(num / BPS_DENOM);
}

inline uint64_t fee_bps_ceil(uint64_t amount, uint64_t bps) {
    const __uint128_t num = static_cast<__uint128_t>(amount) * bps;
    return static_cast<uint64_t>((num + BPS_DENOM - 1ULL) / BPS_DENOM);
}

inline uint64_t linear_vest(uint64_t total, uint64_t elapsed, uint64_t cliff, uint64_t duration) {
    if (duration == 0 || elapsed < cliff) return 0;
    if (elapsed >= duration) return total;
    const __uint128_t num = static_cast<__uint128_t>(total) * elapsed;
    return static_cast<uint64_t>(num / duration);
}

inline bool validate_bps_sum(const std::vector<uint32_t>& legs) {
    if (legs.empty()) return false;
    uint32_t sum = 0;
    for (uint32_t b : legs) {
        if (b == 0 || b > BPS_DENOM) return false;
        sum += b;
    }
    return sum == BPS_DENOM;
}

} // namespace px_math
