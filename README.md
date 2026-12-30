# WAX / Antelope Smart-Contract Testing Patterns

An educational reference showing how to structure WAX / Antelope C++17 contracts for **fast, deterministic, layered testing** without fighting slow local blockchain node setups.

- **Status**: Educational example — **not deployed on WAX mainnet and not audited**.

## The Three-Layer Testing Pyramid for WAX Contracts

1. **Layer 1 — Pure Logic Header (`contracts/include/math_core.hpp`)**:
   - Contains zero `<eosio/...>` headers.
   - Compiles both inside `waxteam/cdt` (WASM) and with any host C++17 compiler (`g++` / `clang++`) for instant property and boundary tests.
2. **Layer 2 — Executable Invariant Mirrors (`src/math_core.mjs` + `test/math_core.test.mjs`)**:
   - Zero-dependency `node --test` specs locking rounding edges (`floor` vs `ceil`), overflow boundaries, and vesting cliffs in CI on every PR.
3. **Layer 3 — Deterministic CDT Compilation & ABI Generation (`reusable-ci-v1.1.0`)**:
   - Compiles `contracts/src/wax_testing_patterns.cpp` twice inside `waxteam/cdt:v5.0.3wax02-v4.1.0` and fails if WASM or ABI bytes differ.

A duration of `0` pays `0`, not the total. A vest of `10` over `3` seconds pays `3`, then `6`, then `10`. The last second adds `4`. [DURATION-ZERO.md](DURATION-ZERO.md).

## Running Tests & Compilation

```bash
npm test
```

## Common Misconceptions

- **"You can only test Antelope contracts by spinning up a full local `nodeos`."** False. 80%+ of contract bugs live in pure math, rounding, parsing, and state-transition invariants that are faster and cleaner to test in isolated headers + invariant suites before running full integration tests (e.g. Vert/WharfKit/testnet).
- **"If a contract compiles with `-O3`, the build is automatically reproducible."** False. Always pin the CDT container image by SHA-256 digest and run a two-pass determinism check.

## Read More

- [WAX Developer Docs — Smart Contracts](https://docs.wax.io/build/dapp-development/smart-contract-quickstart/)
- [Antelope CDT Reference](https://docs.antelope.io/)

MIT — Pixel Journey
