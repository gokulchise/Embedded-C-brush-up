#!/bin/sh
set -eu
cd "$(dirname "$0")"
gcc -std=c11 -O0 main.c -o inspect_elf
nm -S inspect_elf > symbols.txt
readelf -SW inspect_elf > sections.txt
size inspect_elf > sizes.txt
rm inspect_elf
