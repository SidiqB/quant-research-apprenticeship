# A past-only moving mean

This C++17 exercise separates feature construction from arrival of a new observation. With a two-observation window and input 10, 20, 30, 40, outputs are missing, missing, 15, 25. `observe` returns the mean of the preceding full window, then records its argument. Changing the current observation cannot change the feature returned for that observation.

Run `make cpp-lagged-mean` from the repository root. Tests cover warm-up, window expiry, current-observation isolation, one-observation windows and invalid-input state preservation.

Inputs are finite positive values up to 1e12. A zero window is rejected. This simple implementation recomputes the mean in O(window) time with O(window) storage to avoid accumulated subtract/add drift. Rounding remains possible. Observation order is caller-controlled; there are no timestamps, missing-data rules or execution model. This is a feature-building lesson, not evidence that a moving-average strategy earns money. Correct lagging alone cannot prevent all backtest leakage.

## Independent window audit

`make cpp-lagged-mean-oracle` checks 4,000 observations across window sizes 1, 2, 7 and 31. A separate long-double sum over explicit preceding indices checks the incremental object's output, including every warm-up transition and repeated window expiry. Four invalid observations are injected before each valid observation to verify rejection does not silently advance history. A fixed seed makes failures reproducible. These tests cover sampled paths, not every possible input or allocation failure.

These assertion-based tests deliberately reject builds with `NDEBUG` defined. Such a build would remove checks and even observation calls inside assertions, allowing a misleading successful run. Use test compiler flags without `-DNDEBUG`; this restriction applies to the test programs, not the library.

## Runtime memory and undefined-behavior checks

`make cpp-sanitizers` builds and runs the drawdown, lagged-mean, turnover-cost and online-variance test programs with AddressSanitizer and UndefinedBehaviorSanitizer. It uses isolated temporary binaries and removes them afterward, so ordinary builds are unaffected. A compiler supporting these sanitizers is required; unsupported toolchains fail visibly. These checks exercise the existing cases and do not prove that every execution is safe.
