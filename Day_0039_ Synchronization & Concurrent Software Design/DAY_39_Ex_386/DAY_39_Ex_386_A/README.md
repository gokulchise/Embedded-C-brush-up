# Exercise 386 — Capstone: Close-and-drain diagnostic worker pool

**Objective:** Process 10000 diagnostic IDs exactly once across three workers; close the queue, drain accepted work, join, then release resources.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Three workers drain a shared four-item queue. Each worker owns its local totals. Atomic per-job test counters detect duplicates; join then verify every ID and release resources. Job completion order is unspecified.

**Actual output:**
```text
3 workers; 10000 jobs; sum=49995000; exactly once and drain PASS
```
