# Exercise 373 — Condition variable and predicate-based waiting

**Objective:** Wait on a protected predicate, including a case where publication happens before the wait.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Check the protected predicate in a while loop. A signal is only a notification and does not persist as a queued event. The predicate also handles early publication.

**Actual output:**
```text
Predicate wait and early publication: PASS
```
