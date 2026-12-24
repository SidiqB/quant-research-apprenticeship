# Compounding simple returns

Run `make cpp-compound-returns`. Input values are fractions: 0.1 is a 10% gain. Total return is the product of (1+r) minus one, not the sum of returns. A 10% gain followed by a 10% loss produces -1%; a 100% gain followed by a 50% loss returns to the starting value.

The implementation sums `log1p(r)` and converts back with `expm1`, retaining tiny returns that would disappear when first added to 1. A -100% return gives permanent zero wealth, but subsequent inputs are still validated. Empty history gives zero return. This educational contract accepts finite returns in [-1,10], rejecting larger gains rather than silently accepting arbitrary magnitudes. Nonfinite compounded results raise overflow errors.

Assumes a single reinvested wealth path without external cash flows. Fees must already be reflected in returns; it does not annualise, account for deposits, or forecast performance. Summation still rounds, very deep losses can round to -100%, and log/exp calculations are not exact. Tests cover hand-calculated paths, tiny returns, ruin, invalid data and overflow.

## Independent product audit

`make cpp-compound-oracle` compares 1,000 deterministic 50-period paths with direct multiplication of gross returns in `long double`. The test uses moderate returns to keep this reference well conditioned and also checks reversal and insertion of a zero return. Some platforms give `long double` no extra precision; the reference remains algorithmically independent, not an arbitrary-precision oracle. A separate case checks that later total loss dominates large preceding gains. Order invariance concerns final compounded return only: path-dependent drawdowns and trading decisions can change when returns are reordered.
