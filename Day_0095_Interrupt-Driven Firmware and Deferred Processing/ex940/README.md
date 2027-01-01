# Exercise 940 — Interrupt-to-foreground SPSC ring

## Practical question
Implement and verify interrupt-to-foreground spsc ring.

## Requirements and contract
One producer, one consumer, eight slots with one reserved. Zero initialize. Reject full and preserve output on empty. Release/acquire protects non-atomic data; no multiple producers.

## Complexity
O(1) per operation.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
