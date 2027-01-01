# Exercise 837 — Fused sensor statistics

## Question
Calculate sum, minimum and maximum in one traversal; reject empty input without altering output.

## Complexity and contract
O(n) time, O(1) auxiliary storage; at most 256 int16_t samples.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
