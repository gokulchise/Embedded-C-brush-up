#!/bin/sh
set -eu
cd "$(dirname "$0")"
bin=$(mktemp)
trap 'rm -f "$bin"' EXIT HUP INT TERM
for d in ex*; do
  echo "$d"
  gcc -std=c11 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie "$d/module.c" "$d/main.c" -o "$bin"
  "$bin"
done
