# Exercise 380 — Counting credits with a condition variable

**Objective:** Implement a bounded counting-credit resource with predicate-based waits and overflow rejection.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Increment credits only below capacity. Wait while zero and consume exactly one credit under the mutex. This is not a FIFO fairness guarantee.

**Actual output:**
```text
4 credits consumed; capacity and wait PASS
```
