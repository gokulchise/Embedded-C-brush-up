# Exercise 1146 — Integrated authenticated configuration admission

## Practical question and requirements
Accept a version-1 seven-byte envelope (version, opcode 2, big-endian uint32 sequence, setpoint 0..100). Require trusted verifier covering the entire envelope and tag, then trusted atomic durable commit of sequence AND setpoint. Publish RAM state only after commit. Caller loads trusted initial state, serializes calls, and reloads after uncertain commits. Authentication and persistence are mocked, not production security.

## Complete answer
See module.h (API), module.c (implementation), main.c (executable tests). Initialize state to zero unless specified; use valid pointers and documented extents. Serialized calls; callbacks must not reenter.

## Verification
`gcc -std=c11 -Wall -Wextra -Wpedantic -Werror module.c main.c -o exercise && ./exercise`

Expected result: see output.txt for recorded execution.

## Scope
Host-side educational implementation. No hardware timing, ISR synchronization, cryptographic security or physical persistence verified. Tick comparisons assume elapsed time less than a full wrap.
