# Exercise 1174 — Validated measurement-to-telemetry pipeline

## Practical question and requirements
Validate 12-bit raw reading, convert with endpoint scaling to 3300 mV, encode big-endian, then append XOR check byte. Preserve output on invalid input.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
