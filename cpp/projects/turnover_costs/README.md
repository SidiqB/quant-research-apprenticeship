# Turnover and proportional trading costs

Run `make cpp-turnover-costs`. This C++ exercise sums absolute changes in risky-asset weights and multiplies by a charge per unit of notional traded. A move from cash to one asset trades 1 unit; switching entirely between two assets trades 2 units (one sale plus one purchase). At 10 basis points per side these cost 0.1% and 0.2% of reference portfolio value respectively. No half-turnover convention is used.

Supply current pre-trade weights, including drift since the last rebalance, and intended post-trade weights against the same reference portfolio value. Cash is the residual and is not charged separately. Inputs are finite, long-only and unlevered, with a 1e-12 tolerance on weight totals. Asset identities/order must agree; the function can only check lengths.

This is a first-order cost estimate, not a self-financing execution solver. It excludes spreads beyond the supplied rate, market impact, fixed fees, taxes, rounding, funding, and changes in the denominator caused by costs. It cannot establish strategy profitability. Tests cover cash entry, full rotation, unchanged positions, symmetry and invalid inputs.
