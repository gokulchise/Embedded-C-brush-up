# Exercise 385 — Closeable bounded queue and drain semantics

**Objective:** Implement a bounded blocking FIFO that wakes blocked producers and consumers on close, drains accepted items, and rejects new items.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Close rejects new pushes and broadcasts to wake both kinds of waiter. Accepted items remain available until the queue is empty. Destroy only after all users have exited.

**Actual output:**
```text
Close rejects pushes, drains FIFO, ends empty pop: PASS
```
