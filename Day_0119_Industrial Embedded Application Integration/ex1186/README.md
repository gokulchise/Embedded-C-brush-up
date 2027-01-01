# Exercise 1186 — Integrated tank-level controller

## Practical question and requirements
Logical pump command: start explicitly when healthy; fill at <=1000, stop at >=3000; retain command in deadband. Invalid measurement or external trip latches fault; reset only healthy, then separate start. Freshness expires at age >=5; call service periodically.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
