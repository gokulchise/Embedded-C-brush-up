# Exercise 1236 — Integrated bounded sensor-to-telemetry pipeline

## Practical question and requirements
Model acquisition -> processing -> transmission. Raw ADC 0..4095, input/output FIFOs each capacity four, conversion to rounded mV at 3300 mV full scale. Process at most one record per call; never consume input when output full. Transport send failure preserves oldest output (mock failure has no side effect). Serialized calls, no reentry. Track rejected acquisitions saturating.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
