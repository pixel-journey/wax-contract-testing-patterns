#include <eosio/eosio.hpp>
#include "math_core.hpp"
#include <vector>

using namespace eosio;

/**
 * Educational Contract Testing Architecture for WAX / Antelope.
 *
 * Teaches:
 * - Separating pure C++17 math & invariant rules into a header (contracts/include/math_core.hpp)
 *   with zero CDT dependencies so the exact same functions can be unit-tested natively AND compiled to WASM
 * - Keeping the CDT contract layer thin: auth checks, table reads/writes, and delegating math to px_math
 * - Exposing [[eosio::read_only]] query actions to verify on-chain parity with off-chain test vectors
 *
 * Educational example — not deployed on mainnet and not audited.
 */
CONTRACT wax_testing_patterns : public contract {
public:
    using contract::contract;

    struct fee_preview {
        uint64_t floor_fee = 0;
        uint64_t ceil_fee = 0;
    };

    [[eosio::action, eosio::read_only]]
    fee_preview previewfee(uint64_t amount, uint64_t bps) {
        check(bps <= px_math::BPS_DENOM, "bps exceeds 10000");
        return fee_preview{
            px_math::fee_bps_floor(amount, bps),
            px_math::fee_bps_ceil(amount, bps)
        };
    }

    [[eosio::action, eosio::read_only]]
    uint64_t previewvest(uint64_t total, uint64_t elapsed, uint64_t cliff, uint64_t duration) {
        check(duration > 0 && cliff <= duration, "invalid vesting schedule");
        return px_math::linear_vest(total, elapsed, cliff, duration);
    }

    [[eosio::action, eosio::read_only]]
    bool checklegs(const std::vector<uint32_t>& legs) {
        return px_math::validate_bps_sum(legs);
    }
};
