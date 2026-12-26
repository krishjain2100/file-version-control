#!/bin/sh
# Runs PROGRAM on each tests/cases/*.in and compares the output with the .out file next to it.
# Usage: tests/run.sh PROGRAM
program=$1
cases=$(dirname "$0")/cases
failures=0
for input in "$cases"/*.in; do
    name=$(basename "$input" .in)
    # Snapshot times are different in every run
    if "$program" < "$input" | sed -E 's/[0-9]{4}-[0-9]{2}-[0-9]{2} [0-9:]{8}/TIME/' | diff "$cases/$name.out" -; then
        echo "ok      $name"
    else
        echo "FAILED  $name"
        failures=$((failures + 1))
    fi
done
[ "$failures" -eq 0 ]
