# Exercise 1230 — Queue peek and transactional bulk receive

## Practical question and requirements
Copy up to four requested values from queue in FIFO order; peek leaves queue unchanged, consume removes all requested values. Insufficient count preserves queue and output. Caller supplies nonoverlapping output.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
