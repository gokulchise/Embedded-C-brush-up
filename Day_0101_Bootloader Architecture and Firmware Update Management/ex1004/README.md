# Exercise 1004 — Incremental image CRC

## Practical question
Calculate CRC-16/CCITT-FALSE across chunks. Check known test vector and every split of generated buffers. CRC is accidental corruption detection only.

## Complexity
O(N).

## Run
Compile `module.c main.c` using C11 GCC; keep assertions enabled. The test application demonstrates valid and invalid cases. See output.txt for the recorded run.

## Contract
Single execution context; initialize state objects to zero unless the test specifies otherwise. Buffer pointers must designate real objects of the documented extent, and input/output storage must not overlap. No target hardware, secure boot or power-cut guarantees are established.
