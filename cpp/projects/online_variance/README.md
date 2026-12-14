# Online sample variance

Run `make cpp-online-variance`. This C++17 exercise updates a count, mean and sum of squared deviations as observations arrive. It uses the update `delta = x - old_mean`, `new_mean = old_mean + delta/n`, `M2 += delta*(x-new_mean)`, then returns `M2/(n-1)` for sample variance. It does not retain the history.

For 1, 2, 3, 4, 5 the sample variance is 2.5. Adding a constant offset should not change it; the test repeats the example with an offset of 1e12, a case that is awkward for subtracting two large raw moments. Constant data have zero variance. Fewer than two observations are rejected.

The educational domain is finite observations with magnitude at most 1e100 and at most one billion observations. These bounds keep intermediate magnitudes within double range; they do not eliminate rounding. Rejected observations leave state unchanged. The estimator is not rolling, weighted or annualised, and no claim of unbiasedness is made for dependent financial returns. Units are the square of the input units. This is not a volatility forecast.
