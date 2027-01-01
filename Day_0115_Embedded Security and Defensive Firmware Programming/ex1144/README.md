# Exercise 1144 — Bounded token-bucket request limiter

## Practical question and requirements
Capacity four tokens, refill one per five ticks, discard surplus refill when full; consume one token per accepted request. Clock monotonic modulo 2^32, call within one wrap.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
