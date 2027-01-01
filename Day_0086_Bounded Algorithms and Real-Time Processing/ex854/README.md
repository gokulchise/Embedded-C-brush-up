# Exercise 854 — Incremental block histogram

## Question
Process at most budget ADC categories per invocation; reject invalid category at current cursor; earlier valid progress is retained.

## Complexity and contract
O(budget) per call; O(1) state for four bins.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
