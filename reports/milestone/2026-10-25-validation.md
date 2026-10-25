# Validation - 25 October 2026

L002e asks how an adverse delayed fill changes wealth, and how execution costs differ from
holding gains. The note records the hypothesis, fixed synthetic protocol, primary sources,
equations, seven worked scenarios and limitations. No real data, dependency or production
C++ change is introduced. No personal-review transition or empirical result is inferred.

## Experiment

Seven hand-authored cases pass actual C++ delayed_order/try_buy processing and independent
Decimal per-share valuation. Five fills have wealth 997, 993, 999, 1023, 987; missing and model-
rejected fills both have wealth 1020 at mark 55, unchanged cash 800/shares 4 and no fee. Filled
execution costs relative to the same quantity at observed 50 with zero fee are 3, 7, 1, 7, 7.
The two unfilled cases retain null cost; no opportunity-cost claim is made. The initial
wealth is 1000. At mark 55 the filled trade adds 3 versus no trade, while existing shares add 20.

All seven decision/caller snapshots remain unchanged, complete hand accounts agree, and
wealth changes, no-trade comparisons and the execution-cost identity reconcile. Two standalone
invocations produce byte-identical JSON. Each compiles correct source and two mutants fresh
with Apple Clang 21/C++17, Wall/Wextra/Wpedantic/Werror and UBSan with recovery disabled;
each of the three binaries executes twice with identical stdout and empty stderr/status 0.
The omitted-fee control fails the reference-fill hand account; observed-price debit fails the
adverse-fill hand account. Both compiled/executed successfully before the comparison failed.
A third, noncompiled control changes the reporting mark to the fill and fails hand valuation.
Six malformed marks (0,-1,10001,true,50.5,null) are rejected. Actual Python -O is refused.

The new verifier reuses verify_future_invariance.probe solely to build/run actual C++ traces;
its financial reference is independent Decimal valuation and hand-authored expected values.
The selected prefix is cash 800/shares 4/observed 50/events 0,1,2. This is a fixed experiment,
not an arbitrary-input cost API or exhaustive-history test. Existing invalid-trace, integer
boundary and invariance suites remain in make check. Known earlier mutation limits remain.

## Repository checks

make check completed successfully: 608 Python tests; Ruff lint and 64 formatted files; strict
mypy for 21 package files; 66 savings checks, 30 parser checks, 75 parser oracle comparisons,
four golden-output checks and all existing fractional/readiness/accounting checks. These
include 8351 buy-boundary comparisons, fresh five-program accounting reproduction, timeline,
event contract, delayed traces and 340 invariance comparisons across 360 resolutions, plus
the new adverse-fill target and its controls. Standard Make binaries rebuild due to changed
Makefile; temporary probe drivers compile fresh. pip --no-cache-dir check passes. No measured
coverage percentage is claimed. New verifier lint/format and executable checks passed first run.

## Teaching PDF and review

The four-page PDF has 10267 normalized source characters matching extracted text exactly.
Renderer headings/page-origin checks pass. All four final Poppler pages were visually inspected:
no clipping, split tables, stranded text or overlap. Render log is empty with the existing
writable font configuration. One artifact operation marker was used for one output. No layout
repair was needed and no PDF edits followed visual QA.

Complete staged diff, PDF extracted text, file sizes and local Markdown links are inspected
before commit. Sensitive/contact/branding and whitespace scans pass; each artifact is
under 1 MB. Existing no-reply identity is retained. No unrelated files are staged. Detailed
hashes and QA evidence are pinned in the dated experiment validation JSON.

## Cadence, progress and publication boundary

Existing main began clean and aligned with origin at 680d3e2 after successful approved fetch;
initial restricted fetch failed DNS. Open issues: 0. Exact baseline CI 40087121455 succeeded.
Shared atomic run lock held. London draw 3 is persisted and reused; real committer-date history
shows 0 prior programme commits today. All earlier pending packages have integration receipts.
This is one coherent new lesson; no extra lesson or artificial split is added. Sunday synthesis
shares the remaining two slots after this commit and remains separate from the daily task.

L002a-e are complete within their bounded scope; L002f reproduction/consolidation is next.
C003b/C004/C005/Q011-13 and lawful-data Q004a/Q005b gates remain; trend/later strategy windows
are conditional. Sidiq review: Not yet reviewed. No input blocks synthetic continuation.
Daily schedule remains 08:00 Europe/London including today's return to GMT; no schedule change.
Stop new research after 31 December and request next scope.

The authorised normal push and independent remote verification follow this commit. Exact SHA,
push outcome and remote CI status are recorded in work/run-2026-10-25/publication-receipt.json
and automation memory; this pre-publication record does not invent their outcome.
