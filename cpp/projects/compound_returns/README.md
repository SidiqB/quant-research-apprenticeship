# Compounding simple returns

Run `make cpp-compound-returns`. Input values are fractions: 0.1 is a 10% gain. Total return is the product of (1+r) minus one, not the sum of returns. A 10% gain followed by a 10% loss produces -1%; a 100% gain followed by a 50% loss returns to the starting value.

The implementation sums `log1p(r)` and converts back with `expm1`, retaining tiny returns that would disappear when first added to 1. A -100% return gives permanent zero wealth, but subsequent inputs are still validated. Empty history gives zero return. This educational contract accepts finite returns in [-1,10], rejecting larger gains rather than silently accepting arbitrary magnitudes. Nonfinite compounded results raise overflow errors.

Assumes a single reinvested wealth path without external cash flows. Fees must already be reflected in returns; it does not annualise, account for deposits, or forecast performance. Summation still rounds, very deep losses can round to -100%, and log/exp calculations are not exact. Tests cover hand-calculated paths, tiny returns, ruin, invalid data and overflow.

## Independent product audit

`make cpp-compound-oracle` compares 1,000 deterministic 50-period paths with direct multiplication of gross returns in `long double`. The test uses moderate returns to keep this reference well conditioned and also checks reversal and insertion of a zero return. Some platforms give `long double` no extra precision; the reference remains algorithmically independent, not an arbitrary-precision oracle. A separate case checks that later total loss dominates large preceding gains. Order invariance concerns final compounded return only: path-dependent drawdowns and trading decisions can change when returns are reordered.

## Same final return, different drawdown

Run `make cpp-return-path-example` from the repository root. The checked example
connects this exercise to the drawdown accumulator. Starting with wealth 1:

| Returns | Wealth after each period | Total return | Maximum drawdown |
| --- | --- | --- | --- |
| +25%, -20%, +25%, -20% | 1.25, 1, 1.25, 1 | 0% | 20% |
| +25%, +25%, -20%, -20% | 1.25, 1.5625, 1.25, 1 | 0% | 36% |

Both products are `(1.25 * 0.8)^2 = 1`. In the second path, two consecutive
losses produce `1 - 0.8^2 = 36%` drawdown. Reordering returns preserves their
final product but changes the path risk. Arithmetic average returns are +2.5%
per period in both cases; this is not compound growth.

The example includes starting wealth in drawdown and checks a first-period loss,
so a loss before any later peak is not omitted. It uses fixed, positive-wealth
paths, no fees or external cash flows, and period-end observations only. It is
not a general return-to-wealth converter: ruin, overflow and intraperiod risk
need separate treatment. Runtime checks verify the hand-calculated results
without relying on assertions enabled by compiler flags.

## Command-line calculator

Run `make cpp-compound-cli`, then:

```sh
printf '0.1 0.1\n' | build/cpp/compound_returns/compound-return
```

This prints approximately `0.21`: a 21% total return, not 20%. Input is
whitespace-separated fractional simple returns (0.1 means 10%, not 0.1%).
Empty input returns zero. Each token must be a complete number in [-1, 10];
NaN, infinity, trailing junk, and commas are rejected. A -100% return does
not bypass validation of later values. Computation overflow is an error.

Successful runs emit one number and exit 0. Invalid data or I/O errors exit 2
with a diagnostic on stderr. Input/calculation errors emit no result; a write
failure can occur after partial output. Values are buffered in memory, so space
usage grows with the input. This is a teaching CLI for bounded local inputs.
Run `make cpp-compound-cli-check PYTHON=python3` for interface regression checks.

Command-line arguments are rejected with exit 2. To read a file, use shell
redirection (`build/cpp/compound_returns/compound-return < returns.txt`);
passing a filename or return as an argument does not supply input.
