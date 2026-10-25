"""Reconcile seven synthetic C++ delayed fills with hand costs and marked wealth."""

import copy
import hashlib
import json
from decimal import Decimal
from pathlib import Path

from verify_future_invariance import BUY, SOURCE, probe

if not __debug__:
    raise RuntimeError("Run without -O")

ROOT = Path(__file__).resolve().parents[1]
FIXTURE = ROOT / "experiments/portfolio_accounting/adverse_fill_cases.json"


def validate_cases(cases):
    """This is a fixed teaching protocol, not an arbitrary raw-input interface."""
    assert len(cases) == 7
    assert len({c["name"] for c in cases}) == 7
    for case in cases:
        assert case["cash"] == 800 and type(case["cash"]) is int
        assert case["shares"] == 4 and type(case["shares"]) is int
        assert case["observed_price"] == 50 and type(case["observed_price"]) is int
        for key, value in [("available", 0), ("decision", 1), ("resolution", 2)]:
            assert type(case[key]) is int and case[key] == value
        assert type(case["mark"]) is int and 1 <= case["mark"] <= 10000
        fill = case["fill_price"]
        assert fill is None or (type(fill) is int and 1 <= fill <= 10000)


def reconcile(rows, cases):
    results = []
    assert len(rows) == len(cases)
    for i, (row, case) in enumerate(zip(rows, cases, strict=True)):
        assert row[:5] == [i, 1, 2, 800, 4], "Decision differs"
        assert row[9:] == [800, 4], "Caller changed"
        status, cash, shares, fee = row[5:9]
        expected = case["expected"]
        assert [status, cash, shares, fee] == [
            expected[k] for k in ("status", "cash", "shares", "fee")
        ], f"Hand account differs: {case['name']}"
        mark, observed = Decimal(case["mark"]), Decimal(case["observed_price"])
        # Value one share at a time; do not copy the C++ debit equation as an oracle.
        before = Decimal(800) + sum([observed] * 4, Decimal(0))
        no_trade = Decimal(800) + sum([mark] * 4, Decimal(0))
        wealth = Decimal(cash) + sum([mark] * shares, Decimal(0))
        delta, incremental = wealth - before, wealth - no_trade
        execution_cost = None
        if status == "filled":
            fill = Decimal(case["fill_price"])
            execution_cost = Decimal(2) * (fill - observed) + Decimal(fee)
            ideal = Decimal(800) - sum([observed] * 2) + sum([mark] * 6)
            assert ideal - wealth == execution_cost, "Execution cost identity differs"
            assert delta == 4 * (mark - observed) + 2 * (mark - fill) - fee
        else:
            assert status in ("unresolved", "rejected_by_model")
            assert (cash, shares, fee, incremental) == (800, 4, 0, 0)
            assert delta == 4 * (mark - observed)
        measured = dict(
            wealth=int(wealth),
            wealth_change=int(delta),
            incremental_vs_no_trade=int(incremental),
            execution_cost=None if execution_cost is None else int(execution_cost),
        )
        assert measured == {k: expected[k] for k in measured}, (
            f"Hand valuation differs: {case['name']}"
        )
        results.append(dict(name=case["name"], status=status, cash=cash, shares=shares, **measured))
    return results


def main():
    fixture = json.loads(FIXTURE.read_text())
    assert fixture["data_kind"] == "synthetic_fixed_scenarios"
    cases = fixture["cases"]
    validate_cases(cases)
    source = SOURCE.read_text()
    rows, output = probe(source, cases)
    results = reconcile(rows, cases)
    controls = []
    for name, new in [
        ("omitted_fee", "trace.request, fill_price, 0"),
        ("observed_price_debit", "trace.request, observed_price, 3"),
    ]:
        old = "trace.request, fill_price, 3"
        assert source.count(old) == 1
        changed, _ = probe(source.replace(old, new), cases)
        try:
            reconcile(changed, cases)
        except AssertionError as error:
            assert "Hand account differs" in str(error)
            controls.append(dict(name=name, compiled=True, detected=str(error)))
        else:
            raise AssertionError(("Undetected C++ control", name))
    # A common reporting mistake: silently replace the independent mark with the fill.
    wrong_mark = copy.deepcopy(cases)
    wrong_mark[1]["mark"] = wrong_mark[1]["fill_price"]
    try:
        reconcile(rows, wrong_mark)
    except AssertionError as error:
        assert "Hand valuation differs" in str(error)
        controls.append(dict(name="fill_used_as_mark", compiled=False, detected=str(error)))
    else:
        raise AssertionError("Undetected mark control")
    invalid_marks = [0, -1, 10001, True, 50.5, None]
    for mark in invalid_marks:
        invalid = copy.deepcopy(cases)
        invalid[0]["mark"] = mark
        try:
            validate_cases(invalid)
        except AssertionError:
            pass
        else:
            raise AssertionError(("Invalid mark accepted", mark))
    print(
        json.dumps(
            dict(
                task="L002e",
                study_date="2026-10-25",
                data_kind=fixture["data_kind"],
                cases=results,
                hand_reconciliations=len(results),
                invalid_marks_rejected=len(invalid_marks),
                controls=controls,
                fresh_cpp_builds=3,
                runs_per_build=2,
                source_sha256=hashlib.sha256(SOURCE.read_bytes()).hexdigest(),
                buy_sha256=hashlib.sha256(BUY.read_bytes()).hexdigest(),
                fixture_sha256=hashlib.sha256(FIXTURE.read_bytes()).hexdigest(),
                output_sha256=hashlib.sha256(output).hexdigest(),
                scope="Selected fixed buys; no real execution calibration or profitability claim",
            ),
            indent=2,
            sort_keys=True,
        )
    )


if __name__ == "__main__":
    main()
