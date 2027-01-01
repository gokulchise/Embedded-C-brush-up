# Exercise 377 — Global lock ordering and deadlock prevention

**Objective:** Transfer balances in both directions using a global lock order; verify total conservation.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Acquire both account mutexes by increasing stable index regardless of transfer direction. Release in reverse order. All callers must obey the same ordering.

**Actual output:**
```text
10000 opposing transfers; total=20000; PASS
```
