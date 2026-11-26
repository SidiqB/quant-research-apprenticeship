# Maximum drawdown in C++

This small exercise measures the largest observed percentage fall from a previous wealth peak. For 100, 80, 120, 60, 130 the maximum drawdown is 50%: the fall from 120 to 60 remains the worst even after recovery.

Scan once, updating the running peak and the largest `1 - wealth / peak`. Runtime is O(n); additional working memory is O(1). Inputs must be nonempty, finite and strictly positive. The return value is a fraction, not a percentage.

Run from the repository root:

```sh
make cpp-drawdown
```

Tests cover recovery, monotonic paths, a single observation, invalid inputs and very large finite values. This is an educational calculation, not a trading strategy. It excludes zero/negative wealth, does not adjust deposits or withdrawals, and only observes supplied samples: intraperiod losses can be missed. Floating-point rounding affects extreme ratios. Use a consistent wealth series after fees; maximum drawdown alone says nothing about recovery time or future risk.
