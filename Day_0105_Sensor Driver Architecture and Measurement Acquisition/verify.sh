#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
for d in ex*; do
    [ -d "$d" ] || continue
    gcc -std=c11 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie "$d/module.c" "$d/main.c" -lm -o "$tmp/test"
    printf '%s: ' "$d"
    "$tmp/test"
done
