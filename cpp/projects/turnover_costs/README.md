# Turnover and proportional trading costs

Run `make cpp-turnover-costs`. This C++ exercise sums absolute changes in risky-asset weights and multiplies by a charge per unit of notional traded. A move from cash to one asset trades 1 unit; switching entirely between two assets trades 2 units (one sale plus one purchase). At 10 basis points per side these cost 0.1% and 0.2% of reference portfolio value respectively. No half-turnover convention is used.

Supply current pre-trade weights, including drift since the last rebalance, and intended post-trade weights against the same reference portfolio value. Cash is the residual and is not charged separately. Inputs are finite, long-only and unlevered, with a 1e-12 tolerance on weight totals. Asset identities/order must agree; the function can only check lengths.

This is a first-order cost estimate, not a self-financing execution solver. It excludes spreads beyond the supplied rate, market impact, fixed fees, taxes, rounding, funding, and changes in the denominator caused by costs. It cannot establish strategy profitability. Tests cover cash entry, full rotation, unchanged positions, symmetry and invalid inputs.

## Why yesterday's target is not today's holding

Run `make cpp-drift-cost-example`. Start with 50 currency units in each asset. If the first gains 50% and the second is flat, holdings become 75 and 50: wealth 125, weights 60% and 40%. Returning to 50/50 means selling 12.5 and buying 12.5, trading 25 in total. At 10 basis points per traded unit the first-order fee is 0.025. Comparing the unchanged target with yesterday's target incorrectly reports zero cost.

The executable checks the weight-based result against the independent holdings calculation, using explicit runtime checks that remain active in release builds. This assumes fee-free target notionals before subtracting the estimated fee; it does not solve the small adjustment needed for exactly self-financing post-fee weights.

`make cpp-turnover-oracle` audits 1,000 deterministic eight-asset portfolios against an independent integer-holdings notional calculation. Residual cash varies between cases. It also checks linear scaling in fee rates and invariance under consistent asset reordering. Tests use a fixed reference wealth and do not validate a post-fee execution solver.

Weight totals and traded notional use compensated summation to reduce accumulated rounding error. A regression with one million equal weights checks that a fully invested portfolio is not falsely rejected by the total-weight tolerance. Compensation reduces error but does not make floating-point arithmetic exact; do not compile this calculation with reassociation options such as `-ffast-math`.

The header rejects compilers advertising `__FAST_MATH__`. With `-O2 -ffast-math`, reassociation can erase the compensation and reproduce false rejection of the million-weight regression. A compile-time error makes that unsupported configuration visible before results are used. This guard covers the compiler macro, not every possible toolchain-specific unsafe floating-point option.
