#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
for i in $(seq 287 296); do
    extra=""
    if [ "$i" -ge 295 ]; then extra=monitor.c; fi
    gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -g -no-pie "ex$i.c" $extra -o "$tmp/ex$i"
    "$tmp/ex$i" > "ex${i}_output.txt"
    printf 'Exercise %s: ' "$i"
    cat "ex${i}_output.txt"
done
