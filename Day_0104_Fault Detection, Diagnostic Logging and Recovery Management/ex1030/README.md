# Exercise 1030: Overwrite-oldest diagnostic trace ring

## Practical question
Maintain four most recent event IDs; overwrite oldest when full and saturate lost count. Read in chronological insertion order.

## Complexity
O(1) insertion and indexed read.

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
