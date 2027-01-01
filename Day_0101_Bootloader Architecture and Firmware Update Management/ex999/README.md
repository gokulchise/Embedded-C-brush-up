# Exercise 999 — Portable firmware manifest decoder

## Practical question
Decode a 7-byte manifest: format=1, board ID, version, big-endian image length (16-bit), big-endian CRC16. Accept board 7, nonzero version and lengths 1..64. Preserve output on failure.

## Complexity
O(1).

## Run
Compile `module.c main.c` using C11 GCC; keep assertions enabled. The test application demonstrates valid and invalid cases. See output.txt for the recorded run.

## Contract
Single execution context; initialize state objects to zero unless the test specifies otherwise. Buffer pointers must designate real objects of the documented extent, and input/output storage must not overlap. No target hardware, secure boot or power-cut guarantees are established.
