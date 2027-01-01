# Exercise 1156 — Integrated fault-injected sensor service

## Practical question and requirements
Implement a periodic sensor service with one read per due tick, retain previous measurement on failure, latch fault after 3 consecutive failures, require explicit reset, and block stale reads after 6 ticks. Compare all six-step histories against a separate reference; backend serialized, clock monotonic modulo 2^32.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
