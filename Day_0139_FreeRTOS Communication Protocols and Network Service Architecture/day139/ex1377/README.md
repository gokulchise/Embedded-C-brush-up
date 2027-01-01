# Exercise 1377: Incremental length-prefixed frame parser

## Practical question and requirements
Parse frames with one-byte payload length 1–4 and exactly that many payload bytes; reject invalid length and resume at next byte. Framing assumes trusted alignment; no CRC.

## Verification
Executable host assertions and recorded output. No actual hardware timing or kernel scheduling verified.

Use root README for build instructions. All state objects are serialized or owned by one task. Time differences assume monotonic elapsed time shorter than a full counter cycle.
