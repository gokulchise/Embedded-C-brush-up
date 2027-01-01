#!/bin/sh
set -eu
cd "$(dirname "$0")"
build=$(mktemp -d)
trap 'rm -rf "$build"' EXIT
for src in ex*/main.c; do
  echo "=== $src ==="
  gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-pie -no-pie "$src" -lm -o "$build/exercise"
  "$build/exercise"
done
