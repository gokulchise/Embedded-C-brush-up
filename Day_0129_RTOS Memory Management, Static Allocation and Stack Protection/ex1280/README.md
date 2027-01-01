# Exercise 1280 — Stack high-water and margin

## Practical question and requirements
Estimate unused bytes from the low end of a downward-growing stack filled with 0xA5. Report low margin when fewer than 16 untouched bytes remain.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Calls are serialized except exercises explicitly using C11 threads or atomics. Use initialized objects; mutex operations assume a functioning host threading runtime. No access to protected fields outside the API during concurrent use.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -pthread module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
