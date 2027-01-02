PYTHON ?= .venv/bin/python
CXX = c++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -Werror
NOTE_DATE ?= 2026-10-10
.PHONY: check test lint types experiment purging-experiment manifest-experiment access-experiment fold-experiment ingestion-experiment calendar-audit calendar-experiment corporate-action-experiment membership-experiment terminal-experiment lagged-return-experiment cpp-savings cpp-check note
check: test lint types cpp-check

test:
	$(PYTHON) -m pytest -q
lint:
	$(PYTHON) -m ruff check src tests scripts
	$(PYTHON) -m ruff format --check src tests scripts
types:
	$(PYTHON) -m mypy
experiment:
	$(PYTHON) scripts/availability_experiment.py
purging-experiment:
	$(PYTHON) scripts/purging_experiment.py

manifest-experiment:
	$(PYTHON) scripts/manifest_experiment.py

access-experiment:
	$(PYTHON) scripts/access_experiment.py

fold-experiment:
	$(PYTHON) scripts/fold_experiment.py

ingestion-experiment:
	$(PYTHON) scripts/ingestion_experiment.py

calendar-experiment:
	$(PYTHON) scripts/calendar_experiment.py

calendar-audit:
	$(PYTHON) scripts/calendar_contract_audit.py

corporate-action-experiment:
	$(PYTHON) scripts/corporate_action_experiment.py

membership-experiment:
	$(PYTHON) scripts/membership_experiment.py

terminal-experiment:
	$(PYTHON) scripts/terminal_experiment.py

lagged-return-experiment:
	$(PYTHON) scripts/lagged_return_experiment.py

SAVINGS_SRC = cpp/projects/savings_growth/savings.cpp
SAVINGS_HEADER = cpp/projects/savings_growth/savings.hpp

build/cpp/savings_growth/savings: cpp/projects/savings_growth/main.cpp $(SAVINGS_SRC) $(SAVINGS_HEADER) Makefile
	mkdir -p build/cpp/savings_growth
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(SAVINGS_SRC) -o $@

cpp-savings: build/cpp/savings_growth/savings
	./build/cpp/savings_growth/savings

.PHONY: cpp-text-years
build/cpp/savings_growth/text_vs_years: cpp/projects/savings_growth/text_vs_years.cpp $(SAVINGS_SRC) $(SAVINGS_HEADER) Makefile
	mkdir -p build/cpp/savings_growth
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(SAVINGS_SRC) -o $@

cpp-text-years: build/cpp/savings_growth/text_vs_years
	./build/cpp/savings_growth/text_vs_years

build/cpp/savings_growth/test_savings: cpp/projects/savings_growth/test_savings.cpp $(SAVINGS_SRC) $(SAVINGS_HEADER) Makefile
	mkdir -p build/cpp/savings_growth
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(SAVINGS_SRC) -o $@

.PHONY: cpp-conversion-contract
build/cpp/savings_growth/conversion_contract: cpp/projects/savings_growth/conversion_contract.cpp Makefile
	mkdir -p build/cpp/savings_growth
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

cpp-conversion-contract: build/cpp/savings_growth/conversion_contract
	./build/cpp/savings_growth/conversion_contract

YEARS_SRC = cpp/projects/savings_growth/years.cpp
YEARS_HEADER = cpp/projects/savings_growth/years.hpp

build/cpp/savings_growth/test_years: cpp/projects/savings_growth/test_years.cpp $(YEARS_SRC) $(YEARS_HEADER) $(SAVINGS_SRC) $(SAVINGS_HEADER) Makefile
	mkdir -p build/cpp/savings_growth
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(YEARS_SRC) $(SAVINGS_SRC) -o $@

build/cpp/savings_growth/parse_years_demo: cpp/projects/savings_growth/parse_years_demo.cpp $(YEARS_SRC) $(YEARS_HEADER) $(SAVINGS_SRC) $(SAVINGS_HEADER) Makefile
	mkdir -p build/cpp/savings_growth
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(YEARS_SRC) $(SAVINGS_SRC) -o $@

.PHONY: cpp-parse-years
cpp-parse-years: build/cpp/savings_growth/parse_years_demo
	./build/cpp/savings_growth/parse_years_demo

build/cpp/savings_growth/years_probe: cpp/projects/savings_growth/years_probe.cpp $(YEARS_SRC) $(YEARS_HEADER) Makefile
	mkdir -p build/cpp/savings_growth
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(YEARS_SRC) -o $@

.PHONY: cpp-years-oracle
cpp-years-oracle: build/cpp/savings_growth/years_probe
	$(PYTHON) scripts/years_boundary_oracle.py

FRACTIONAL_SRC = cpp/projects/savings_growth/fractional_failure.cpp

build/cpp/savings_growth/fractional-correct: $(FRACTIONAL_SRC) $(YEARS_SRC) $(YEARS_HEADER) $(SAVINGS_SRC) $(SAVINGS_HEADER) Makefile
	mkdir -p build/cpp/savings_growth
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< $(YEARS_SRC) $(SAVINGS_SRC) -o $@

build/cpp/savings_growth/fractional-wrong: $(FRACTIONAL_SRC) $(YEARS_SRC) $(YEARS_HEADER) $(SAVINGS_SRC) $(SAVINGS_HEADER) Makefile
	mkdir -p build/cpp/savings_growth
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -DWRONG_ADAPTER $< $(YEARS_SRC) $(SAVINGS_SRC) -o $@

.PHONY: cpp-fractional-failure
cpp-fractional-failure: build/cpp/savings_growth/fractional-correct build/cpp/savings_growth/fractional-wrong
	$(PYTHON) scripts/verify_fractional_failure.py

cpp-check: cpp-years-readiness cpp-fractional-failure cpp-years-oracle build/cpp/savings_growth/savings build/cpp/savings_growth/test_savings build/cpp/savings_growth/text_vs_years build/cpp/savings_growth/conversion_contract build/cpp/savings_growth/test_years build/cpp/savings_growth/parse_years_demo
	./build/cpp/savings_growth/test_savings
	./build/cpp/savings_growth/test_years
	./build/cpp/savings_growth/savings > build/cpp/savings_growth/actual.txt
	diff -u cpp/projects/savings_growth/expected.txt build/cpp/savings_growth/actual.txt
	./build/cpp/savings_growth/text_vs_years > build/cpp/savings_growth/text_vs_years_actual.txt
	diff -u cpp/projects/savings_growth/text_vs_years_expected.txt build/cpp/savings_growth/text_vs_years_actual.txt
	./build/cpp/savings_growth/conversion_contract > build/cpp/savings_growth/conversion_contract_actual.txt
	diff -u cpp/projects/savings_growth/conversion_contract_expected.txt build/cpp/savings_growth/conversion_contract_actual.txt
	./build/cpp/savings_growth/parse_years_demo > build/cpp/savings_growth/parse_years_actual.txt
	diff -u cpp/projects/savings_growth/parse_years_expected.txt build/cpp/savings_growth/parse_years_actual.txt

note:
	$(PYTHON) scripts/render_note.py research_log/$(NOTE_DATE).md reports/daily/$(NOTE_DATE)-learning-note.pdf

.PHONY: cpp-years-readiness
cpp-years-readiness:
	$(PYTHON) scripts/verify_years_readiness.py

build/cpp/portfolio_accounting/marked_wealth: cpp/projects/portfolio_accounting/marked_wealth.cpp Makefile
	mkdir -p build/cpp/portfolio_accounting
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

.PHONY: cpp-marked-wealth
cpp-marked-wealth: build/cpp/portfolio_accounting/marked_wealth
	$(PYTHON) scripts/verify_marked_wealth.py

cpp-check: cpp-marked-wealth

build/cpp/portfolio_accounting/buy_equations: cpp/projects/portfolio_accounting/buy_equations.cpp Makefile
	mkdir -p build/cpp/portfolio_accounting
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $< -o $@

.PHONY: cpp-buy-equations
cpp-buy-equations: build/cpp/portfolio_accounting/buy_equations
	$(PYTHON) scripts/verify_buy_equations.py

cpp-check: cpp-buy-equations

.PHONY: cpp-account-state
cpp-account-state:
	$(PYTHON) scripts/verify_account_state.py

cpp-check: cpp-account-state

.PHONY: cpp-validated-buy
cpp-validated-buy:
	$(PYTHON) scripts/verify_validated_buy.py

cpp-check: cpp-validated-buy

.PHONY: cpp-buy-boundaries
cpp-buy-boundaries:
	$(PYTHON) scripts/verify_buy_boundaries.py

cpp-check: cpp-buy-boundaries

.PHONY: cpp-accounting-reproduce
cpp-accounting-reproduce:
	$(PYTHON) scripts/reproduce_accounting.py

cpp-check: cpp-accounting-reproduce

.PHONY: decision-timeline
decision-timeline:
	$(PYTHON) scripts/verify_decision_timeline.py

check: decision-timeline

.PHONY: event-contract
event-contract:
	$(PYTHON) scripts/verify_event_contract.py

check: event-contract

.PHONY: cpp-delayed-order
cpp-delayed-order:
	$(PYTHON) scripts/verify_delayed_order.py

cpp-check: cpp-delayed-order

.PHONY: cpp-future-invariance
cpp-future-invariance:
	$(PYTHON) scripts/verify_future_invariance.py

cpp-check: cpp-future-invariance

.PHONY: cpp-adverse-fill
cpp-adverse-fill:
	$(PYTHON) scripts/verify_adverse_fill.py

cpp-check: cpp-adverse-fill

.PHONY: cpp-drawdown
cpp-drawdown:
	mkdir -p build/cpp/drawdown
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/drawdown/test_drawdown.cpp -o build/cpp/drawdown/test_drawdown
	./build/cpp/drawdown/test_drawdown

cpp-check: cpp-drawdown

.PHONY: cpp-drawdown-oracle
cpp-drawdown-oracle:
	mkdir -p build/cpp/drawdown
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/drawdown/test_oracle.cpp -o build/cpp/drawdown/test_oracle
	./build/cpp/drawdown/test_oracle

cpp-check: cpp-drawdown-oracle

.PHONY: cpp-drawdown-cli
cpp-drawdown-cli:
	mkdir -p build/cpp/drawdown
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/drawdown/main.cpp -o build/cpp/drawdown/drawdown

.PHONY: cpp-lagged-mean
cpp-lagged-mean:
	mkdir -p build/cpp/lagged_mean
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/lagged_mean/test.cpp -o build/cpp/lagged_mean/test
	./build/cpp/lagged_mean/test

cpp-check: cpp-lagged-mean

.PHONY: cpp-lagged-mean-oracle
cpp-lagged-mean-oracle:
	mkdir -p build/cpp/lagged_mean
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/lagged_mean/test_oracle.cpp -o build/cpp/lagged_mean/test_oracle
	./build/cpp/lagged_mean/test_oracle

cpp-check: cpp-lagged-mean-oracle

.PHONY: cpp-drawdown-cli-check
cpp-drawdown-cli-check: cpp-drawdown-cli
	$(PYTHON) cpp/projects/drawdown/test_cli.py

cpp-check: cpp-drawdown-cli-check

.PHONY: cpp-sanitizers
cpp-sanitizers:
	CXX="$(CXX)" sh scripts/check_cpp_sanitizers.sh

.PHONY: cpp-turnover-costs
cpp-turnover-costs:
	mkdir -p build/cpp/turnover_costs
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/turnover_costs/test.cpp -o build/cpp/turnover_costs/test
	./build/cpp/turnover_costs/test

cpp-check: cpp-turnover-costs

.PHONY: cpp-drift-cost-example
cpp-drift-cost-example:
	mkdir -p build/cpp/turnover_costs
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/turnover_costs/drift_example.cpp -o build/cpp/turnover_costs/drift_example
	./build/cpp/turnover_costs/drift_example

cpp-check: cpp-drift-cost-example

.PHONY: cpp-turnover-oracle
cpp-turnover-oracle:
	mkdir -p build/cpp/turnover_costs
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/turnover_costs/test_oracle.cpp -o build/cpp/turnover_costs/test_oracle
	./build/cpp/turnover_costs/test_oracle

cpp-check: cpp-turnover-oracle

.PHONY: cpp-online-variance
cpp-online-variance:
	mkdir -p build/cpp/online_variance
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/online_variance/test.cpp -o build/cpp/online_variance/test
	./build/cpp/online_variance/test

cpp-check: cpp-online-variance

.PHONY: cpp-variance-oracle
cpp-variance-oracle:
	mkdir -p build/cpp/online_variance
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/online_variance/test_oracle.cpp -o build/cpp/online_variance/test_oracle
	./build/cpp/online_variance/test_oracle

cpp-check: cpp-variance-oracle

.PHONY: cpp-variance-batch-example
cpp-variance-batch-example:
	mkdir -p build/cpp/online_variance
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/online_variance/batch_example.cpp -o build/cpp/online_variance/batch_example
	./build/cpp/online_variance/batch_example

cpp-check: cpp-variance-batch-example

.PHONY: cpp-variance-cli cpp-variance-cli-check
cpp-variance-cli:
	mkdir -p build/cpp/online_variance
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/online_variance/main.cpp -o build/cpp/online_variance/variance

cpp-variance-cli-check: cpp-variance-cli
	$(PYTHON) cpp/projects/online_variance/test_cli.py

cpp-check: cpp-variance-cli-check

.PHONY: cpp-compound-returns
cpp-compound-returns:
	mkdir -p build/cpp/compound_returns
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/compound_returns/test.cpp -o build/cpp/compound_returns/test
	./build/cpp/compound_returns/test

cpp-check: cpp-compound-returns

.PHONY: cpp-compound-oracle
cpp-compound-oracle:
	mkdir -p build/cpp/compound_returns
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/compound_returns/test_oracle.cpp -o build/cpp/compound_returns/test_oracle
	./build/cpp/compound_returns/test_oracle

cpp-check: cpp-compound-oracle

.PHONY: cpp-return-path-example
cpp-return-path-example:
	mkdir -p build/cpp/compound_returns
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/compound_returns/path_example.cpp -o build/cpp/compound_returns/path_example
	./build/cpp/compound_returns/path_example

cpp-check: cpp-return-path-example

.PHONY: cpp-compound-cli cpp-compound-cli-check
cpp-compound-cli:
	mkdir -p build/cpp/compound_returns
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/compound_returns/main.cpp -o build/cpp/compound_returns/compound-return

cpp-compound-cli-check: cpp-compound-cli
	$(PYTHON) cpp/projects/compound_returns/test_cli.py

cpp-check: cpp-compound-cli-check

.PHONY: cpp-median
cpp-median:
	mkdir -p build/cpp/median
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/median/test.cpp -o build/cpp/median/test
	./build/cpp/median/test

cpp-check: cpp-median

.PHONY: cpp-median-oracle
cpp-median-oracle:
	mkdir -p build/cpp/median
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) cpp/projects/median/test_oracle.cpp -o build/cpp/median/test_oracle
	./build/cpp/median/test_oracle

cpp-check: cpp-median-oracle
