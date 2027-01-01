# Exercise 1001 — Sequential chunk assembly

## Practical question
Accept nonempty chunks only at the current write offset and within a 32-byte declared image. Reject gaps and overflow before copying.

## Complexity
O(chunk length).

## Run
Compile `module.c main.c` using C11 GCC; keep assertions enabled. The test application demonstrates valid and invalid cases. See output.txt for the recorded run.

## Contract
Single execution context; initialize state objects to zero unless the test specifies otherwise. Buffer pointers must designate real objects of the documented extent, and input/output storage must not overlap. No target hardware, secure boot or power-cut guarantees are established.
