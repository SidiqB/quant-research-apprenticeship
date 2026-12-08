#!/bin/sh
# Isolate instrumentation from normal build products and remove it on exit.
set -eu
repo_dir=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
build_dir=$(mktemp -d "${TMPDIR:-/tmp}/quant-sanitizers.XXXXXX")
trap 'rm -rf "$build_dir"' EXIT HUP INT TERM
for source in drawdown/test_drawdown.cpp drawdown/test_oracle.cpp lagged_mean/test.cpp lagged_mean/test_oracle.cpp; do
    "${CXX:-c++}" -std=c++17 -Wall -Wextra -Wpedantic -Werror -g -O1 \
        -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer \
        "$repo_dir/cpp/projects/$source" -o "$build_dir/test"
    "$build_dir/test"
done
printf '%s\n' 'Four numerical test programs passed AddressSanitizer and UndefinedBehaviorSanitizer.'
