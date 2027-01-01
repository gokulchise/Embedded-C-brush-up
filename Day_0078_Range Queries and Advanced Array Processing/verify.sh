#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
for p in ex*/main.c; do
    gcc -std=c11 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer -no-pie "$p" -o "$tmp/run"
    "$tmp/run" > "$tmp/output"
    diff -u "${p%/*}/output.txt" "$tmp/output"
    printf '%s: PASS\n' "$p"
done
