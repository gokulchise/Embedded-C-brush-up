#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
for d in ex*; do
    gcc -std=c11 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie "$d/main.c" -o "$tmp/test"
    "$tmp/test" > "$tmp/output"
    diff "$d/output.txt" "$tmp/output"
    printf '%s PASS\n' "$d"
done
