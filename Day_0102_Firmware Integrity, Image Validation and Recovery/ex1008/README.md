# Exercise 1008 — Fixed-length digest comparison

## Practical question
Compare two 32-byte digest arrays without early exit in source. This exercise does not compute a digest or establish constant-time machine code.

## Complexity
O(32).

## Run
Compile `module.c main.c` using C11 GCC; keep assertions enabled. The test application demonstrates valid and invalid cases. See output.txt for the recorded run.

## Contract
Single execution context; initialize state objects to zero unless the test specifies otherwise. Buffer pointers must designate real objects of the documented extent, and input/output storage must not overlap. No target hardware, secure boot or power-cut guarantees are established.
