# Exercise 846 — Capstone: packed 12-bit ADC telemetry

## Question
Pack pairs of 12-bit ADC values into three bytes, with an even sample count up to 16; reject invalid values and insufficient capacity before writes. Buffers must be disjoint.

## Complexity and contract
O(n) time, O(1) auxiliary storage; 25% fewer payload bytes than uint16_t storage.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
