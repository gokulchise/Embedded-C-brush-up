#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
for d in ex[0-9]*; do
  gcc -std=c11 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie "$d/main.c" -o "$tmp/program"
  "$tmp/program" > "$tmp/output"
  if [ "${1:-}" = --record ]; then cp "$tmp/output" "$d/output.txt"; else diff -u "$d/output.txt" "$tmp/output"; fi
  printf '%s: PASS\n' "$d"
done
