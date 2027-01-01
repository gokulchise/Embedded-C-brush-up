# Exercise 1196 — Level 5 final capstone: industrial process control node

## Practical question and requirements
Combine validated startup config supplied by caller, injected sensor and output drivers, periodic measurement, hysteresis, fault latch, explicit recovery, diagnostics and telemetry. Init requires valid config and successful zero output. Start only with fresh measurement and confirmed zero; service expires at 5 ticks, reads at period 2 ticks, faults on failed/invalid read or hardware trip. Failed output write means physical state unknown; attempt zero on fault, do not rearm until a healthy explicit reset with confirmed zero. Calls serialized; callbacks nonreentrant; logical output only.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
