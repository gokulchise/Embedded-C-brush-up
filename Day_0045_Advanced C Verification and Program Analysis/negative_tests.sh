#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
flags="-std=c11 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie"
gcc $flags -DNDEBUG ex437/main.c -o "$tmp/test"
"$tmp/test"
gcc $flags -DNDEBUG -DINJECT_FAILURE ex437/main.c -o "$tmp/test"
if "$tmp/test" > "$tmp/log" 2>&1; then echo 'Unexpected success'; exit 1; fi
grep 'FAIL:' "$tmp/log"
gcc $flags -DINJECT_UB ex445/main.c -o "$tmp/test"
if "$tmp/test" > "$tmp/log" 2>&1; then echo 'Unexpected success'; exit 1; fi
grep 'runtime error: signed integer overflow' "$tmp/log"
echo 'Expected failure checks: PASS'
