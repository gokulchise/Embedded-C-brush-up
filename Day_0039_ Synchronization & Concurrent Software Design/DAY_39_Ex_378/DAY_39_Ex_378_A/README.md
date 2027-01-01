# Exercise 378 — Try-lock with rollback of partial acquisition

**Objective:** Acquire two mutexes without blocking; release the first when the second is unavailable.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** If the second mutex is busy, release the first. A successful call owns both locks; a failed call owns neither.

**Actual output:**
```text
Second-lock contention; rollback and retry PASS
```
