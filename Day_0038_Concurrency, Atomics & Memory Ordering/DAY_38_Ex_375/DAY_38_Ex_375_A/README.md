# Exercise 375 — Reference counting and final-release synchronization

**Objective:** Give two workers pre-acquired references; synchronize final release before freeing the object.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** All references are acquired before worker start. Acq_rel decrements synchronize final destruction with prior owners. No new reference may be acquired from an unowned raw pointer.

**Actual output:**
```text
Both writes visible at final release; destroyed once: PASS
```
