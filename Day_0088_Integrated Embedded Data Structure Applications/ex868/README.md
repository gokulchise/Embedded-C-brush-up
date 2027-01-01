# Exercise 868 — Histogram median of quantized samples

## Question
Find the lower median of up to eight samples with values 0 through 15; reject invalid samples.

## Complexity and contract
O(n+16) time, 16 counters.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
