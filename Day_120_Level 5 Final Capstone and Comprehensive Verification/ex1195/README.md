# Exercise 1195 — Integration failure matrix for command delivery

## Practical question and requirements
Send a logical actuator command; failed write makes output state unknown, inhibits further nonzero requests until explicit successful zero reconciliation. Callback failure can have physical side effects; no claim of physical shutdown.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
