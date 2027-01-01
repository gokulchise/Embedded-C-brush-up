# Exercise 1286 — Static task stack pool supervisor

## Practical question and requirements
Three fixed 64-byte aligned stack slots; generation tokens; guard words; quarantine corrupted slots on release or audit; never reallocate quarantined or exhausted slots. Serialized model, no actual stack switching.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Calls are serialized except exercises explicitly using C11 threads or atomics. Use initialized objects; mutex operations assume a functioning host threading runtime. No access to protected fields outside the API during concurrent use.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror -pthread module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
