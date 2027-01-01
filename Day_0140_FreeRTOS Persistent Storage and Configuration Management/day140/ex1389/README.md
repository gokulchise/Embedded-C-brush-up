# Exercise 1389: CRC-16 record integrity

## Practical question and requirements
Implement CRC-16/CCITT-FALSE polynomial 0x1021 init 0xffff; check standard vector and every single-bit change in a six-byte record.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
