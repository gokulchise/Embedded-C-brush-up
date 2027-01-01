# Exercise 508 — Nested critical sections with saved interrupt state

## Question
Simulate nested critical sections, including an initially masked caller.

## Explanation
Each entry saves prior masking state; restore that state in reverse nesting order. This is a model, not a CPU interrupt primitive.

## Verification
Run `sh ../verify.sh` from this exercise directory, or `sh verify.sh` from the day directory or compile `main.c` with C11. See output.txt for recorded execution. All hardware is simulated.
