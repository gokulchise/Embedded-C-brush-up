#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
for p in ex*/; do
    gcc -std=c11 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie "$p/module.c" "$p/main.c" -o "$tmp/exercise"
    "$tmp/exercise" > "$tmp/output.txt"
    diff -u "$p/output.txt" "$tmp/output.txt"
    printf '%s: PASS\n' "$p"
done
