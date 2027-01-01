# Exercise 368 — Relaxed read-modify-write and concurrent counting

**Objective:** Run four concurrent workers, each incrementing the same atomic counter 25000 times.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Each atomic fetch-add is indivisible. Relaxed ordering is sufficient for a standalone counter; joining workers ensures they have finished.

**Actual output:**
```text
4 workers: count=100000; PASS
```
