# Exercise 372 — Mutex-protected composite state and invariants

**Objective:** Protect a pair of shared counters as one consistent state; validate sum equals three times count.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Protect the whole invariant with one mutex. Independent atomics would not automatically give a coherent multi-field snapshot.

**Actual output:**
```text
Count=10000 sum=30000; invariant PASS
```
