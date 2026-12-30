export const BPS_DENOM = 10000n;

export function safeAddU64(a, b, maxVal) {
  if (a > maxVal || b > maxVal - a) return { ok: false, value: 0n };
  return { ok: true, value: a + b };
}

export function feeBpsFloor(amount, bps) {
  return (amount * bps) / BPS_DENOM;
}

export function feeBpsCeil(amount, bps) {
  return (amount * bps + BPS_DENOM - 1n) / BPS_DENOM;
}

export function linearVest(total, elapsed, cliff, duration) {
  if (duration === 0n || elapsed < cliff) return 0n;
  if (elapsed >= duration) return total;
  return (total * elapsed) / duration;
}

export function validateBpsSum(legs) {
  if (!legs.length) return false;
  let sum = 0;
  for (const b of legs) {
    if (b <= 0 || b > 10000) return false;
    sum += b;
  }
  return sum === 10000;
}
