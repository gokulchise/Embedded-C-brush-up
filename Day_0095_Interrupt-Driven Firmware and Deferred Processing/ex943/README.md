# Exercise 943 — Wrap-safe edge timestamp measurement

## Practical question
Implement and verify wrap-safe edge timestamp measurement.

## Requirements and contract
First edge establishes baseline; later edges produce unsigned elapsed ticks. Caller guarantees less than one counter period between edges.

## Complexity
O(1).

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.
