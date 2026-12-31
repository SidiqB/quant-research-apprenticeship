# Maximum drawdown in C++

This small exercise measures the largest observed percentage fall from a previous wealth peak. For 100, 80, 120, 60, 130 the maximum drawdown is 50%: the fall from 120 to 60 remains the worst even after recovery.

Scan once, updating the running peak and the largest `(peak - wealth) / peak`. Runtime is O(n); additional working memory is O(1). Inputs must be nonempty, finite and strictly positive. The return value is a fraction, not a percentage.

Run from the repository root:

```sh
make cpp-drawdown
```

Tests cover recovery, monotonic paths, a single observation, invalid inputs and very large finite values. This is an educational calculation, not a trading strategy. It excludes zero/negative wealth, does not adjust deposits or withdrawals, and only observes supplied samples: intraperiod losses can be missed. Floating-point rounding affects extreme ratios. Use a consistent wealth series after fees; maximum drawdown alone says nothing about recovery time or future risk.

## Independent validation

`make cpp-drawdown-oracle` compares the linear algorithm against an independent quadratic calculation on 1,000 reproducible generated positive wealth paths. It also verifies invariance under a currency-unit rescaling and preservation of historical drawdown after a new high. The oracle enumerates all earlier/later pairs rather than maintaining a running peak, making it useful for detecting errors in the production scan. Generated cases supplement the explicit boundary tests; they do not prove correctness for all floating-point inputs.

Subtract before dividing to retain relative accuracy for tiny losses near a peak. Because both values are positive and the peak is at least the current value, this subtraction cannot overflow. An adjacent-double regression checks this case using relative error; an absolute tolerance alone would hide it.

## Try your own wealth path

Build with `make cpp-drawdown-cli`, then run:

```sh
printf '100 80 120 60 130\n' | build/cpp/drawdown/drawdown
```

The output is `0.5`, a fraction (50%). Input is whitespace-separated positive finite numbers, not CSV. Invalid tokens, empty input and nonpositive/nonfinite values produce an error on standard error and exit status 2 without a result. The tool processes observations incrementally with constant numerical-state memory; it retains only the current input token, not the entire path.

`DrawdownAccumulator` supports streaming feeds through `add(value)` and `value()`. Querying an empty accumulator throws. Rejected observations leave the previous state intact. The vector API delegates to the same accumulator; the independent quadratic oracle continues to check results. Input-token memory is still proportional to the longest token.

Run `make cpp-drawdown-cli-check PYTHON=python3` for repeatable black-box interface tests. These check successful output, whitespace and scientific notation, a long stream, and rejection without partial output after malformed input. They use only the Python standard library and run through `cpp-check`, so the CLI contract is checked alongside the numerical implementation.

The CLI flushes and checks standard output before reporting success. A failed write returns status 2 with an error diagnostic, so pipelines can detect a result that was not delivered. A failed write may already have emitted part of the result; output is not transactional.

The CLI accepts values on stdin only. Positional values, filenames and flags
are rejected with exit 2 rather than ignored. Use shell input redirection
(`< values.txt`) to supply a file.
