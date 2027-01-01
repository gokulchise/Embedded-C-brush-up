# Exercise 893 — Qualified hysteretic alarm latch

## Question
Assert after three consecutive samples >= high; clear active after two consecutive samples <= low; latch until acknowledged while inactive. Samples in deadband reset qualification.

## Complexity and contract
O(1) per sample, fixed state.

## Verification
Run `main.c` with assertions enabled. The included main function checks the implementation against expected results or an independent reference. Host-only; caller supplies initialized state, valid buffer extents and serialized access.
