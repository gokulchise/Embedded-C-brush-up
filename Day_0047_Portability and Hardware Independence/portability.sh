#!/bin/sh
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT HUP INT TERM
build(){ gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror "$@" -o "$work/exercise"; "$work/exercise"; }
for option in -fsigned-char -funsigned-char; do
  echo "=== $option ==="
  build "$option" ex457/main.c
done
echo '=== Short enums ==='
build -fshort-enums ex461/main.c
echo '=== Alternate configuration ==='
build -DCHANNELS=8 -DCLOCK_HZ=168000000 ex462/main.c
for option in -DCHANNELS=0 -DCHANNELS=9 -DCLOCK_HZ=0 -DCLOCK_HZ=200000000; do
  if gcc -std=c11 "$option" -c ex462/main.c -o "$work/bad.o" > "$work/error.txt" 2>&1; then
    echo "Unexpected success: $option" >&2; exit 1
  fi
  grep -q 'static assertion failed' "$work/error.txt"
  echo "Rejected $option: PASS"
done
