# Exercise 1181 — Priority fault aggregation

## Practical question and requirements
Four fault bits; report highest priority critical bit first, then lower ones. Reject unknown mask bits and preserve output.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
