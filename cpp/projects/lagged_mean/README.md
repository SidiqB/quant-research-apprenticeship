# A past-only moving mean

This C++17 exercise separates feature construction from arrival of a new observation. With a two-observation window and input 10, 20, 30, 40, outputs are missing, missing, 15, 25. `observe` returns the mean of the preceding full window, then records its argument. Changing the current observation cannot change the feature returned for that observation.

Run `make cpp-lagged-mean` from the repository root. Tests cover warm-up, window expiry, current-observation isolation, one-observation windows and invalid-input state preservation.

Inputs are finite positive values up to 1e12. A zero window is rejected. This simple implementation recomputes the mean in O(window) time with O(window) storage to avoid accumulated subtract/add drift. Rounding remains possible. Observation order is caller-controlled; there are no timestamps, missing-data rules or execution model. This is a feature-building lesson, not evidence that a moving-average strategy earns money. Correct lagging alone cannot prevent all backtest leakage.
