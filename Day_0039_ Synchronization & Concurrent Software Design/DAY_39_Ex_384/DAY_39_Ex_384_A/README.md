# Exercise 384 — Callbacks outside locks and registration lifetime

**Objective:** Snapshot a registered callback under a lock, invoke outside it, and prevent unregistration during active calls.

Compile: `gcc -std=c11 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -Werror -pthread main.c -o exercise`

Run: `./exercise`. See the recorded `output.txt`. POSIX threads on a host; not an MCU ISR implementation.

**Explanation:** Pin callback/context lifetime by incrementing in-flight count before unlocking. Unregistration is rejected until callbacks finish. The callback itself is responsible for any needed synchronization.

**Actual output:**
```text
Callback outside lock; active unregister rejected; PASS
```
