# Exercise 382 — Consistent shared snapshots and versioned updates

**Objective:** Use a mutex to copy coherent state and reject updates based on obsolete versions.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Copy all fields under the same lock. Reject stale expected versions and invalid candidate ranges. Prevent version wrap to avoid reusing identifiers.

**Actual output:**
```text
Version=10001; stale commit rejected; coherent snapshots PASS
```
