# A duration of 0 pays nothing. The last second pays the remainder.

`linearVest` returns `0` when `duration` is `0`. It does not treat a zero duration as "already finished."

A vest of `10` over `3` seconds, with no cliff:

| Elapsed | Paid | Added this second |
| --- | --- | --- |
| 1 | `3` | `3` |
| 2 | `6` | `3` |
| 3 | `10` | `4` |

The last second adds `4`, not another `3`. The total is paid because elapsed has reached the duration, and the earlier floors left a remainder.

`1` at `1` bps floors to `0` and ceils to `1`. An empty list of legs is not a complete split. A single leg of `10000` is.

This file does not compile the contract.
