# Online sample variance

Run `make cpp-online-variance`. This C++17 exercise updates a count, mean and sum of squared deviations as observations arrive. It uses the update `delta = x - old_mean`, `new_mean = old_mean + delta/n`, `M2 += delta*(x-new_mean)`, then returns `M2/(n-1)` for sample variance. It does not retain the history.

For 1, 2, 3, 4, 5 the sample variance is 2.5. Adding a constant offset should not change it; the test repeats the example with an offset of 1e12, a case that is awkward for subtracting two large raw moments. Constant data have zero variance. Fewer than two observations are rejected.

The educational domain is finite observations with magnitude at most 1e100 and at most one billion observations. These bounds keep intermediate magnitudes within double range; they do not eliminate rounding. Rejected observations leave state unchanged. The estimator is not rolling, weighted or annualised, and no claim of unbiasedness is made for dependent financial returns. Units are the square of the input units. This is not a volatility forecast.

## Independent reference calculation

`make cpp-variance-oracle` checks 100 deterministic streams of 200 bounded integers. Every prefix after the first observation is compared against `(n*sum(x*x)-sum(x)*sum(x))/(n*(n-1))`, whose numerator is computed exactly in 64-bit integer arithmetic for these bounds. It also checks that multiplying inputs by eight multiplies variance by 64, and that a single sample is rejected. The integer formula is a test oracle only: using raw floating-point moments in production can suffer cancellation, and larger integer ranges could overflow.

## Combining batches

`merge(other)` combines the count, mean and squared-deviation state of disjoint batches without storing observations. It includes the between-batch mean difference; simply averaging batch variances is incorrect. Empty batches are identities. Merging an object with itself deliberately duplicates its observations. Overlapping batches therefore double-count data: callers must track batch membership. Tests compare every split of a fixed batch with sequential processing and check the count limit without allocating a large data set. Floating-point results can depend slightly on merge order.

## Why averaging batch variances fails

Run `make cpp-variance-batch-example`. Batches [1, 3] and [9, 11] each have sample variance 2, but their means differ. The combined mean is 6, and squared deviations total 68, so combined sample variance is 68/3, about 22.666667. Averaging the batch variances gives 2 and discards variation between batch means. The executable verifies the merge against this independent calculation using runtime checks active in release builds.

The same issue arises when summarising data partitions: retain counts, means and squared-deviation state, and combine disjoint partitions. A variance alone is insufficient to reconstruct the combined result.

## Choose the denominator explicitly

`population_variance()` returns M2/n to describe the supplied observations as the complete population; `sample_variance()` returns M2/(n-1). For [1,2,3,4,5], these are 2 and 2.5. A single observation has population variance zero but insufficient data for sample variance. Empty data are rejected by both. Neither method silently chooses an estimator based on data size. The independent integer oracle checks both denominators at every eligible prefix. Choosing n-1 alone does not correct dependence, selection bias or nonstationarity in financial data.

## Calculate your own sequence

Build with `make cpp-variance-cli`, then pipe whitespace-separated numbers into `build/cpp/online_variance/variance`. For example, `printf '1 2 3 4 5\n' | build/cpp/online_variance/variance` prints sample 2.5 and population 2. This interface requires at least two observations because it reports both measures. Invalid tokens and out-of-domain values return status 2, a diagnostic on stderr and no partial output. Run `make cpp-variance-cli-check PYTHON=python3` for the interface checks.

The CLI flushes and checks standard output before reporting success. A failed write returns status 2 with an error diagnostic, so pipelines can detect a result that was not delivered. A failed write may already have emitted part of the result; output is not transactional.

The CLI accepts values on stdin only. Positional values, filenames and flags
are rejected with exit 2 rather than ignored. Use shell input redirection
(`< values.txt`) to supply a file.
