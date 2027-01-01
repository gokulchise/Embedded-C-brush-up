#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
if gcc -std=c11 -DTEST_UNSUPPORTED -c main.c -o "$tmp/test.o" >"$tmp/diagnostic" 2>&1; then
    echo 'ERROR: unsupported type compiled'; exit 1
fi
cat "$tmp/diagnostic"
grep -q '_Generic' "$tmp/diagnostic"
echo 'Unsupported type compilation rejected: PASS'
