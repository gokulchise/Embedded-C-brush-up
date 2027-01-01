# Exercise 1011 — Monotonic anti-rollback floor policy

## Practical question
Advance a modeled trusted version floor only after an authenticated confirmed image; reject lower versions. Real security needs protected persistent state.

## Complexity
O(1).

## Run
Compile `module.c main.c` using C11 GCC; keep assertions enabled. The test application demonstrates valid and invalid cases. See output.txt for the recorded run.

## Contract
Single execution context; initialize state objects to zero unless the test specifies otherwise. Buffer pointers must designate real objects of the documented extent, and input/output storage must not overlap. No target hardware, secure boot or power-cut guarantees are established.
