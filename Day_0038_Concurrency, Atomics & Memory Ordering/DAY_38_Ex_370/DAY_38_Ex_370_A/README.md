# Exercise 370 — Release/acquire publication of a measurement

**Objective:** Publish a non-atomic measurement once, using a release store and acquire load as the synchronization handoff.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** The release store publishes earlier writes. An acquire load that observes it makes the non-atomic measurement available. Do not overwrite this one-shot payload while the reader accesses it.

**Actual output:**
```text
Measurement=365 tick=100; publication PASS
```
