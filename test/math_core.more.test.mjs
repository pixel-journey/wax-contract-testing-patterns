import test from "node:test";
import assert from "node:assert/strict";
import { feeBpsCeil, feeBpsFloor, linearVest, validateBpsSum } from "../src/math_core.mjs";

test("a duration of 0 pays nothing, and the last second pays the remainder", () => {
  assert.equal(linearVest(1000n, 5n, 0n, 0n), 0n);
  assert.equal(linearVest(10n, 1n, 0n, 3n), 3n);
  assert.equal(linearVest(10n, 2n, 0n, 3n), 6n);
  assert.equal(linearVest(10n, 3n, 0n, 3n), 10n);
});

test("1 at 1 bps floors to 0 and ceils to 1, and an empty split is not 100%", () => {
  assert.equal(feeBpsFloor(1n, 1n), 0n);
  assert.equal(feeBpsCeil(1n, 1n), 1n);
  assert.equal(validateBpsSum([]), false);
  assert.equal(validateBpsSum([10000]), true);
});
