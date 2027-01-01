# Exercise 1226 — Priority-inheriting mutex supervisor

## Practical question and requirements
Three tasks with fixed base priority equal to ID. Lock queues contenders once; unlock hands ownership directly to highest-priority waiter. Cancel only a waiting task. Effective owner priority reflects remaining waiters; no nesting, calls serialized.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
