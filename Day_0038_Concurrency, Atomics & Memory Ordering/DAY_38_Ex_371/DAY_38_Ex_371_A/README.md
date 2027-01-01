# Exercise 371 — Reusable single-slot mailbox with ownership handoff

**Objective:** Transfer 10000 ordered values between one producer and one consumer with a reusable slot.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Producer and consumer alternate ownership of one slot using acquire loads and release stores. Both handoff directions matter. The implementation assumes exactly one producer and one consumer.

**Actual output:**
```text
10000 ordered mailbox transfers; PASS
```
