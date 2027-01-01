# Exercise 888 — CRC-protected telemetry frame

## Question
Encode and decode a sensor ID and 16-bit measurement using explicit byte order and CRC-8/ATM polynomial 0x07, init 0. Four-byte frame.

## Complexity and contract
O(frame length); fixed output; distinct buffers.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
