#!/bin/sh
set -eu
cd "$(dirname "$0")"
bin=$(mktemp)
trap 'rm -f "$bin"' EXIT
for d in ex*; do
  gcc -std=c11 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie "$d/module.c" "$d/main.c" -o "$bin"
  "$bin"
done
