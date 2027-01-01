# Exercise 374 — Atomic flag and nonblocking try-lock contract

**Objective:** Implement a nonblocking try-lock; test contention, release and reacquisition.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** A failed try-lock must not clear the flag. Only the successful owner releases it. This is not a general-purpose ISR lock.

**Actual output:**
```text
Try-lock contention and reacquisition: PASS
```
