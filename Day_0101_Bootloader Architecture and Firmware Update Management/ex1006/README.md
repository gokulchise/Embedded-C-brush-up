# Exercise 1006 — Transactional firmware staging manager

## Practical question
Stage a 1..32-byte image in RAM, validate sequential chunks and verify CRC before marking READY. Abort or bad CRC prevents publication; never writes active firmware.

## Complexity
O(chunk length) per append, O(N) finish.

## Run
Compile `module.c main.c` using C11 GCC; keep assertions enabled. The test application demonstrates valid and invalid cases. See output.txt for the recorded run.

## Contract
Single execution context; initialize state objects to zero unless the test specifies otherwise. Buffer pointers must designate real objects of the documented extent, and input/output storage must not overlap. No target hardware, secure boot or power-cut guarantees are established.
