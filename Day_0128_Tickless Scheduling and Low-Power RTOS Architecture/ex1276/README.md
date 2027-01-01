# Exercise 1276 — Integrated tickless periodic scheduler

## Practical question and requirements
Three periodic release sources with periods 3,5,7 ticks. Model sleep planning with maximum 8 ticks, wake guard 1 tick, veto on pending work or lease. Advance by actual elapsed ticks (<= planned sleep for sleep simulation; arbitrary short active advance); accumulate releases, preserve phase and saturate notification counts. No physical sleep entry.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
