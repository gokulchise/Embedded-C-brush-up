# Exercise 1206 — Fixed-priority periodic scheduler model

## Practical question and requirements
Three periodic tasks with periods 3,5,7 ticks and costs 1,2,1. At each tick release jobs, count unfinished jobs as misses and replace them; execute one unit of highest-priority pending job (task index priority). Count idle ticks. The caller supplies consecutive ticks starting at zero; this modulo-phase model is limited to the interval before the 32-bit tick wraps.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
