# Exercise 367 — Atomic object initialization and lock-free inspection

**Objective:** Initialize static and automatic atomic objects, inspect lock-free status, and verify load/store/exchange.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Initialize before concurrent access. A lock-free result applies to the queried object on this host; atomic does not always mean lock-free.

**Actual output:**
```text
Atomic unsigned lock-free: yes; values 42,30; PASS
```
