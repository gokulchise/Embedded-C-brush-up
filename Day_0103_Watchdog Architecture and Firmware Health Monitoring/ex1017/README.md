# Exercise 1017: Wrap-safe heartbeat deadline

## Practical question
Determine whether a heartbeat is still fresh. Reject zero or excessive limits; test across rollover.

## Complexity
O(1) time and storage.

## Contract
Use initialized objects and serialized calls. Ticks are monotonic modulo 2^32; observe before a full counter wrap. Hardware effects are modeled only. See main.c for boundary tests.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror module.c main.c -o exercise`

Run `./exercise` and compare with output.txt. Keep assertions enabled.
