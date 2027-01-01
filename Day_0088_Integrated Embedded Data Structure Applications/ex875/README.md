# Exercise 875 — Adaptive lossless telemetry codec

## Question
Choose raw bytes or run-length pairs based on size, and decode transactionally. Format first byte 0 raw or 1 RLE; at most eight samples.

## Complexity and contract
O(n) time, fixed scratch; distinct buffers.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
