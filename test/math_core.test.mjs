import test from "node:test";
import assert from "node:assert/strict";
import { safeAddU64, feeBpsFloor, feeBpsCeil, linearVest, validateBpsSum } from "../src/math_core.mjs";

test("floor vs ceil rounding on non-divisible amounts", () => {
  assert.equal(feeBpsFloor(101n, 333n), 3n);
  assert.equal(feeBpsCeil(101n, 333n), 4n);
  assert.equal(feeBpsFloor(10000n, 250n), 250n);
  assert.equal(feeBpsCeil(10000n, 250n), 250n);
});

test("safeAddU64 catches overflow at boundary", () => {
  const MAX = (1n << 62n) - 1n;
  assert.deepEqual(safeAddU64(MAX, 1n, MAX), { ok: false, value: 0n });
  assert.deepEqual(safeAddU64(MAX - 5n, 5n, MAX), { ok: true, value: MAX });
});

test("linearVest respects cliff, linear region, and cap", () => {
  assert.equal(linearVest(1000n, 99n, 100n, 1000n), 0n);
  assert.equal(linearVest(1000n, 100n, 100n, 1000n), 100n);
  assert.equal(linearVest(1000n, 1500n, 100n, 1000n), 1000n);
});

test("validateBpsSum enforces exact 10000 sum and non-zero legs", () => {
  assert.equal(validateBpsSum([5000, 3000, 2000]), true);
  assert.equal(validateBpsSum([5000, 5001]), false);
  assert.equal(validateBpsSum([10000, 0]), false);
});
