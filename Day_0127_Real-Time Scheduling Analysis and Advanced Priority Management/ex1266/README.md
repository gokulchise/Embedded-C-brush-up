# Exercise 1266 — Fixed-priority task-set response-time analyzer

## Practical question and requirements
Analyze three tasks in strict priority order (index 0 highest), independent preemptible jobs, constrained deadlines, given blocking bound per task, no jitter. C,D,T 1..1000, C<=D<=T; B<=1000. Compute least fixed point or report deadline miss, all output transactional on failure.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
