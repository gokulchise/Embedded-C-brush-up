#!/bin/sh
set -eu
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT HUP INT TERM
for d in day*/ex*; do
    mode=$(cat "$d/verification_mode.txt")
    echo "$(basename "$d") ($mode)"
    if [ "$mode" = compile ]; then
        gcc -std=c11 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -Icommon/mock -Icommon -DHOST_DOUBLE -c "$d/module.c" -o "$tmp/module.o"
        echo 'PASS: compile only; not run'
    else
        gcc -std=c11 -O1 -g -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -fsanitize=address,undefined -fno-sanitize-recover=all -no-pie -Icommon/mock -Icommon -DHOST_DOUBLE common/main.c "$d/module.c" common/mock/mock.c -o "$tmp/exercise"
        "$tmp/exercise"
    fi
done
