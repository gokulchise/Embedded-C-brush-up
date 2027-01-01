# Exercise 939 — Nested interrupt-mask save and restore

## Practical question
Implement and verify nested interrupt-mask save and restore.

## Requirements and contract
Model a single-core interrupt enable flag. Save prior state when entering, restore in LIFO order. Not actual PRIMASK code.

## Complexity
O(1).

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
