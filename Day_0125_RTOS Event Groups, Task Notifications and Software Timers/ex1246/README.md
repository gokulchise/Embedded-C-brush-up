# Exercise 1246 — Integrated software timer notification service

## Practical question and requirements
Three timers with independent period and one-shot/periodic modes. Poll coalesces multiple expiries per task into a saturating notification count; take clears count. Calls serialized. Elapsed time must be less than a full wrap.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
