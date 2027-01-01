# Exercise 947 — Concurrent atomic event counter

## Practical question
Implement and verify concurrent atomic event counter.

## Requirements and contract
Four threads increment shared atomic unsigned counter 10000 times each. Relaxed ordering sufficient for isolated count; join before final inspection.

## Complexity
O(1) atomic increment.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
