# Exercise 1176 — Integrated industrial measurement controller

## Practical question and requirements
Compose acquisition, threshold hysteresis, lifecycle and telemetry. Start only from stopped; valid readings update cache and alarm; invalid reading latches fault and suppresses output; reset requires healthy signal and clears cache; stop preserves fault latch. Export telemetry only while running with valid cache. Serialized calls; logical alarm only.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
