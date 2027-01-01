# Exercise 946 — Interrupt-driven UART receive pipeline

## Practical question
Implement and verify interrupt-driven uart receive pipeline.

## Requirements and contract
Single producer ISR model and foreground consumer. Eight-slot SPSC queue (seven usable). Producer records saturating drop count; consumer processes at most budget bytes, sums accepted bytes. Atomics must be lock-free on target.

## Complexity
O(1) enqueue; O(B) processing.

## Build
`gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Wundef -Werror -pthread module.c main.c -o exercise`

Run `./exercise`. Keep assertions enabled. Host model only; not a target ISR or hardware timing test.

The 64-bit cumulative count and sum use unsigned modular arithmetic and can wrap over sufficiently long operation.
