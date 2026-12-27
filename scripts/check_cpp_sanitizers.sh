#!/bin/sh
# Isolate instrumentation from normal build products and remove it on exit.
set -eu
repo_dir=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
build_dir=$(mktemp -d "${TMPDIR:-/tmp}/quant-sanitizers.XXXXXX")
trap 'rm -rf "$build_dir"' EXIT HUP INT TERM
test_count=0
for project in drawdown lagged_mean turnover_costs online_variance compound_returns; do
  for source in "$repo_dir/cpp/projects/$project"/test*.cpp; do
    [ -f "$source" ] || { printf '%s\n' "No tests found for $project" >&2; exit 1; }
    printf 'Checking %s\n' "${source#"$repo_dir/"}"
    "${CXX:-c++}" -std=c++17 -Wall -Wextra -Wpedantic -Werror -g -O1 \
        -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer \
        "$source" -o "$build_dir/test"
    "$build_dir/test"
    test_count=$((test_count + 1))
  done
done
printf '%s numerical test programs passed AddressSanitizer and UndefinedBehaviorSanitizer.\n' "$test_count"
