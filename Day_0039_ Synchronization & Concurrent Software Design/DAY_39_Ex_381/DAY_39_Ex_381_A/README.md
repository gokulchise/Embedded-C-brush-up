# Exercise 381 — Cooperative cancellation and joining a worker

**Objective:** Signal a waiting worker to stop, wake it, and join before destroying its resources.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Publish a stop predicate, wake the worker and join it before destroying the condition variable and mutex.

**Actual output:**
```text
Worker awakened, stopped, joined; cleanup PASS
```
