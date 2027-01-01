# Exercise 1204 — Two-task utilization admission

## Practical question and requirements
For independent implicit-deadline periodic tasks on a modeled ideal single CPU, check exact C1/T1 + C2/T2 <= 1; inputs 1..65535 and cost <= period. This is an ideal EDF utilization check, not fixed-priority schedulability.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
