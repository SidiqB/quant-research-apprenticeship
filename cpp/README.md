# C++ learning projects

Run commands from the repository root. Start with C++17 and a working `c++` compiler; validation scripts use Python 3. These are educational examples with explicit assumptions, not production trading systems.

| Order | Project | What to learn | Run |
| --- | --- | --- | --- |
| 1 | [Savings growth](projects/savings_growth/) | Functions, parsing, numerical boundaries | `make cpp-savings` |
| 2 | [Portfolio accounting](projects/portfolio_accounting/) | State updates, rejected orders, cash and holdings | `make cpp-validated-buy PYTHON=python3` |
| 3 | [Drawdown](projects/drawdown/README.md) | Running peaks, streaming state, floating-point precision | `make cpp-drawdown-cli-check PYTHON=python3` |
| 4 | [Past-only mean](projects/lagged_mean/README.md) | Rolling windows, optional results, avoiding current-observation leakage | `make cpp-lagged-mean cpp-lagged-mean-oracle` |
| 5 | [Turnover costs](projects/turnover_costs/README.md) | Traded notional, weight drift, basis points, compensated sums | `make cpp-turnover-costs cpp-turnover-oracle cpp-drift-cost-example` |

For each project, read its input contract before changing code. Predict one result by hand, run the example, then explain a rejected input and one limitation. The independent oracle tests use a different calculation to check results; passing them does not establish profitability or correctness on all inputs.

## Validation

`make cpp-check PYTHON=python3` runs the integrated C++ checks, including older Python-driven accounting experiments. Some checks generate local experiment artifacts; inspect `git status` afterward rather than committing generated files indiscriminately.

`make cpp-sanitizers` instruments every `test*.cpp` program in drawdown, lagged_mean, turnover_costs, online_variance and compound_returns. Each source path is printed before compilation so a failure identifies the affected test. It requires compiler support for AddressSanitizer and UndefinedBehaviorSanitizer; it is not a full-repository sanitizer pass.

Keep assertions enabled for test programs. Avoid `-ffast-math` when assessing numerical contracts: reassociation can invalidate compensated sums. Read individual project limitations before reusing any calculation.
