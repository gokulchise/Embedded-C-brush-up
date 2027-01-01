# Exercise 376 — Capstone: Concurrent SPSC ring with acquire/release

**Objective:** Implement an eight-slot ring with seven usable entries and transfer 100000 values in FIFO order.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Producer owns head and consumer owns tail. Acquire observes the opposite index; release publishes the completed access. One slot remains unused. Busy polling is only for the host demonstration.

**Actual output:**
```text
Capacity=7; 100000 FIFO transfers; full/empty/wrap PASS
```
