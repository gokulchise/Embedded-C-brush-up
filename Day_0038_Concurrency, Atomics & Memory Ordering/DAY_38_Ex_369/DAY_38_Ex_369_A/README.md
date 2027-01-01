# Exercise 369 — Compare-exchange and saturating atomic updates

**Objective:** Increment a shared counter with a saturation ceiling, even under concurrent updates.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Compare-exchange updates the expected value when it fails. Recheck the ceiling after every failed attempt. This loop is not wait-free.

**Actual output:**
```text
Saturating counter=1000; PASS
```
