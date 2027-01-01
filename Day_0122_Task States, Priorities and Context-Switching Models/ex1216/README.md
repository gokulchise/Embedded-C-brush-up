# Exercise 1216 — Integrated priority and blocked-task scheduler

## Practical question and requirements
Three tasks, fixed priorities {0,1,1}. Delay READY tasks 1..4 ticks, suspend READY, resume SUSPENDED. Each tick wakes due tasks, selects highest priority with rotating tie-break preserved across higher-priority execution, executes one abstract unit and advances time. Running is transient. Zero initialize.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
