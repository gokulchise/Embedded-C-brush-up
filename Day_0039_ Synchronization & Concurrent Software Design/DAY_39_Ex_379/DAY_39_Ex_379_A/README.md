# Exercise 379 — Timed predicate waiting with an absolute deadline

**Objective:** Use a monotonic-clock condition variable and one absolute deadline across repeated waits.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Use CLOCK_MONOTONIC for both the condition variable and its absolute deadline. Never restart the timeout following a wakeup. Recheck the predicate while holding the lock.

**Actual output:**
```text
Monotonic deadline timeout and already-ready predicate: PASS
```
