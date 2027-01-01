# Exercise 1290 — Nonblocking mutex admission

## Practical question and requirements
Try to acquire a resource without waiting. Return BUSY distinctly from error. Test a held mutex from a separate thread.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Calls are serialized except exercises explicitly using C11 threads or atomics. Use initialized objects; mutex operations assume a functioning host threading runtime. No access to protected fields outside the API during concurrent use.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -pthread module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
