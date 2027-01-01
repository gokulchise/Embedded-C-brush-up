# Exercise 383 — Lock striping for independent channel counters

**Objective:** Protect eight counters using four independent mutex stripes, with concurrent channel updates.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Use channel modulo stripe count for lock selection. Different stripes may proceed independently; an all-channel snapshot would need additional coordination.

**Actual output:**
```text
8 channels x 4000 counts; 4 lock stripes PASS
```
