# Exercise 1013 — Trial boot attempt reservation

## Practical question
Consume an attempt before authorizing a trial boot. Return to confirmed fallback after exhaustion. Model persistence as successful atomic commit.

## Complexity
O(1).

## Run
Compile `module.c main.c` using C11 GCC; keep assertions enabled. The test application demonstrates valid and invalid cases. See output.txt for the recorded run.

## Contract
Single execution context; initialize state objects to zero unless the test specifies otherwise. Buffer pointers must designate real objects of the documented extent, and input/output storage must not overlap. No target hardware, secure boot or power-cut guarantees are established.
