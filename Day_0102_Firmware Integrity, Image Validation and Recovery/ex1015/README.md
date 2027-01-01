# Exercise 1015 — Redundant boot metadata recovery

## Practical question
Choose a valid committed metadata copy using 16-bit modular generations. Reject equal-generation conflicting payloads and half-range ambiguity. Validity flags represent externally verified metadata.

## Complexity
O(1).

## Run
Compile `module.c main.c` using C11 GCC; keep assertions enabled. The test application demonstrates valid and invalid cases. See output.txt for the recorded run.

## Contract
Single execution context; initialize state objects to zero unless the test specifies otherwise. Buffer pointers must designate real objects of the documented extent, and input/output storage must not overlap. No target hardware, secure boot or power-cut guarantees are established.
