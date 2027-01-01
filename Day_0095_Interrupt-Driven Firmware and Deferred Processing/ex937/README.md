# Exercise 937 — Atomic interrupt event flags

## Practical question
Implement and verify atomic interrupt event flags.

## Requirements and contract
Initialize flags to zero. Producers OR event bits; foreground atomically takes and clears the mask. Repeated bits coalesce; no occurrence count.

## Complexity
O(1) atomic operations; hardware lock freedom must be checked.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
